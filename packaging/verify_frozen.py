"""Verify the frozen v1.0.2 CI inputs, then stage installer payloads without rebuilding."""
import argparse
import hashlib
import json
import pathlib
import shutil
import stat

SOURCE_RUN = "49235165933"
SOURCE_COMMIT = "86503936adfd41e395fda380ba51e4b8d52076cc"
VERSION = "1.0.2"
NAME = "LIBERTY VOCAL STUDIO"

def require(ok, message):
    if not ok:
        raise RuntimeError(message)

def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()

def verify(root, platform):
    manifest = json.loads((root / "release-manifest.json").read_text(encoding="utf-8"))
    require(manifest["schema"] == 1 and manifest["version"] == VERSION and
            manifest["commit"] == SOURCE_COMMIT and manifest["run_id"] == SOURCE_RUN and
            manifest["platform"] == platform and manifest["product"] == NAME, "Wrong release source")
    expected = {"VST3": f"VST3/{NAME}.vst3"}
    if platform == "macOS-arm64":
        expected["AU"] = f"AU/{NAME}.component"
    require(len(manifest["bundles"]) == len(expected), "Wrong bundle count")
    result = {}
    for entry in manifest["bundles"]:
        fmt = entry["format"]
        require(fmt in expected and fmt not in result and entry["path"] == expected[fmt], "Unexpected bundle")
        require(entry["architecture"] == ("arm64" if platform == "macOS-arm64" else "x86_64"), "Wrong architecture")
        bundle = root / entry["path"]
        actual = {p.relative_to(root).as_posix() for p in bundle.rglob("*") if p.is_file()}
        listed = {f["path"] for f in entry["files"]}
        require(actual == listed and len(listed) == len(entry["files"]) and bool(actual), "File set mismatch")
        for f in entry["files"]:
            p = root / f["path"]
            require(p.is_relative_to(bundle) and ".." not in p.parts and not p.is_symlink() and
                    p.stat().st_size == f["bytes"] and digest(p) == f["sha256"], f"Hash mismatch: {p}")
        result[fmt] = bundle
        print(f"Verified frozen {fmt}: {len(actual)} files")
    return result

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=pathlib.Path, required=True)
    parser.add_argument("--platform", choices=["macOS-arm64", "Windows-x64"], required=True)
    parser.add_argument("--stage", type=pathlib.Path, required=True)
    args = parser.parse_args()
    bundles = verify(args.root, args.platform)
    require(not args.stage.exists(), "Staging directory already exists")
    for fmt, bundle in bundles.items():
        dest = (args.stage / "Library" / "Audio" / "Plug-Ins" / ("Components" if fmt == "AU" else "VST3") / bundle.name
                if args.platform == "macOS-arm64" else args.stage / bundle.name)
        shutil.copytree(bundle, dest)
        if args.platform == "macOS-arm64":
            # GitHub artifact ZIP does not preserve executable modes.
            for exe in (dest / "Contents" / "MacOS").iterdir():
                if exe.is_file():
                    exe.chmod(exe.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
        for file in bundle.rglob("*"):
            if file.is_file():
                require(digest(file) == digest(dest / file.relative_to(bundle)), "Staged bytes changed")
    print("Frozen source verified and staged without compilation.")

if __name__ == "__main__":
    main()
