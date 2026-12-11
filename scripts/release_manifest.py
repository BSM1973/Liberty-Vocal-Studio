"""Create a deterministic file manifest of the exact tested plugin bundles.
No binaries are changed, signed, repacked or rebuilt here.
"""
import argparse
import hashlib
import json
import pathlib
import plistlib
import re
import struct
import sys

def require(condition, message):
    if not condition:
        raise RuntimeError(message)

def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()

def parse_moduleinfo(source):
    """Allow JUCE/VST3 trailing commas without changing quoted strings or files."""
    try:
        return json.loads(source)
    except json.JSONDecodeError:
        # Match complete JSON string tokens before considering structural commas.
        tokens = re.compile(r'"(?:\\.|[^"\\])*"|,(?=\s*[}\]])')
        normalized = tokens.sub(lambda m: "" if m.group(0) == "," else m.group(0), source)
        return json.loads(normalized)

def architecture(path, platform):
    with path.open("rb") as stream:
        if platform == "macOS-arm64":
            head = stream.read(8)
            require(len(head) == 8 and head[:4] == b"\xcf\xfa\xed\xfe", f"Not thin 64-bit Mach-O: {path}")
            require(struct.unpack("<I", head[4:])[0] == 0x0100000c, f"Not ARM64: {path}")
            return "arm64"
        require(stream.read(2) == b"MZ", f"Not PE: {path}")
        stream.seek(0x3c)
        offset = struct.unpack("<I", stream.read(4))[0]
        stream.seek(offset)
        require(stream.read(4) == b"PE\0\0", f"Invalid PE header: {path}")
        require(struct.unpack("<H", stream.read(2))[0] == 0x8664, f"Not x64: {path}")
        return "x86_64"

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=pathlib.Path, required=True)
    parser.add_argument("--platform", choices=["macOS-arm64", "Windows-x64"], required=True)
    parser.add_argument("--version", required=True)
    parser.add_argument("--commit", required=True)
    parser.add_argument("--run-id", required=True)
    parser.add_argument("--output", type=pathlib.Path, required=True)
    args = parser.parse_args()
    require(re.fullmatch(r"[0-9a-f]{40}", args.commit) is not None, "Invalid commit SHA")
    name = "LIBERTY VOCAL STUDIO"
    formats = ["VST3", "AU"] if args.platform == "macOS-arm64" else ["VST3"]
    result = {"schema": 1, "product": name, "version": args.version, "commit": args.commit,
              "run_id": args.run_id, "platform": args.platform, "bundles": []}
    for fmt in formats:
        bundle = args.root / fmt / (name + (".component" if fmt == "AU" else ".vst3"))
        require(bundle.is_dir(), f"Missing plugin bundle: {bundle}")
        if args.platform == "macOS-arm64":
            plist_path = bundle / "Contents" / "Info.plist"
            with plist_path.open("rb") as stream:
                info = plistlib.load(stream)
            require(info.get("CFBundleShortVersionString") == args.version, f"Version mismatch: {bundle}")
            exe = bundle / "Contents" / "MacOS" / info["CFBundleExecutable"]
        else:
            exe = bundle / "Contents" / "x86_64-win" / (name + ".vst3")
        arch = architecture(exe, args.platform)
        if fmt == "VST3":
            module = bundle / "Contents" / "Resources" / "moduleinfo.json"
            with module.open(encoding="utf-8-sig") as stream:
                meta = parse_moduleinfo(stream.read())
            require(str(meta.get("Version")) == args.version, f"VST3 module version mismatch: {bundle}")
        if fmt == "AU":
            require(any(c.get("type") == "aumf" and c.get("subtype") == "Lvst" and c.get("manufacturer") == "Lbms"
                        for c in info.get("AudioComponents", [])), "AU identity changed")
        files = []
        for p in sorted(bundle.rglob("*")):
            require(not p.is_symlink(), f"Unexpected symlink in bundle: {p}")
            if p.is_file():
                files.append({"path": p.relative_to(args.root).as_posix(), "bytes": p.stat().st_size, "sha256": sha256(p)})
        require(files and exe.stat().st_size > 0, f"Empty bundle: {bundle}")
        result["bundles"].append({"format": fmt, "path": bundle.relative_to(args.root).as_posix(),
                                  "architecture": arch, "files": files})
        print(f"Verified {fmt}: {arch}, {len(files)} files")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"Release candidate manifest: {args.output}")

if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        print(f"Release artifact validation failed: {error}", file=sys.stderr)
        sys.exit(1)
