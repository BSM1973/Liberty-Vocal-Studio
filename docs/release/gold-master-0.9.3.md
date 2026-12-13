# Liberty Vocal Studio 0.9.3 — technical Gold Master

Technical release gate: PASS, 2026-12-13. Commercial release and final manual listening/DAW acceptance remain pending. The binary version remains 0.9.3; no claim that a 1.0 binary was compiled.

## Frozen evidence
- [Compilation and regression tests](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/48995817723): 54/54 tests on each platform, 104 editor captures plus eight menu-render samples per platform; all 90 controls share the common look; AUVAL passed.
- [Packaging](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49082863199): exact validated binary inputs, no recompilation.
- [Apple notarization](https://github.com/BSM1973/Liberty-ECHO-86/actions/runs/49082907471): Accepted, Developer ID Application and Installer, stapling, Gatekeeper and downloaded installer checks passed.
- [Final installer qualification](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49083665494): both platforms green. macOS package installed, signed payload comparison and AUVAL passed, manual removal verified. Windows exact frozen VST3 installed, SHA-256 files matched and Inno uninstaller removed bundle.

## Approved technical delivery candidates
- [macOS ARM64 signed/notarized PKG](https://github.com/BSM1973/Liberty-ECHO-86/actions/runs/49082907471/artifacts/16662887423) — AU and VST3.
- [Windows x64 unsigned EXE](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49082863199/artifacts/16662494849) — VST3.

Archive digests and expiry metadata are in gold-master-0.9.3.json. These are GitHub artifact ZIP digests, not individual installer file hashes. The archives include installer checksums and source manifests. Retain the exact archives before expiration; do not rebuild or notarize again just to distribute these bytes.

## Remaining commercial acceptance
- Confirm French and English rendering, accents, no overlap, consistent controls, and menu interactions in an actual DAW at relevant sizes.
- Listen to real vocal material in Record and Studio, verify project recall and automation in the user's DAW.
- Windows EXE is unsigned; macOS is Apple Silicon only. No macOS uninstaller is supplied.

No commercial publication, store changes, new branch, or binary modifications are performed by this record.
