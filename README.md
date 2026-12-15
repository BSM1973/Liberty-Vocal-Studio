# Liberty Vocal Studio

Liberty Music Software — vocal multi-effects processor with 200 factory vocal chains across 16 genres, performance macros, dynamics, EQ, spatial effects, pitch analysis and Studio pitch correction.

## Version 1.0.2 — CI green, host qualification pending

- macOS Apple Silicon: AU and VST3; Windows x64: VST3.
- Record mode reports zero plugin latency and provides pitch analysis and MIDI monitoring. Studio mode enables pitch correction, optional adaptive formants and reports 25 ms at 48 kHz.
- Processing mode and formant changes are applied live without requiring the host to reinitialize the plug-in. Host latency is updated on the message thread; the audio thread applies the change at a block boundary.
- MIDI-directed correction supports the shifter's full octave range. MIDI must be routed to the plug-in by the host.
- Full source build [143](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49301381244) on commit `9b1e4521ea6527771765dfce5a97fa9231a59647` passed all 57 tests on Windows and macOS; Apple Audio Unit validation passed on macOS. Native French captures at 900 and 1200 px on both platforms show Settings reporting Studio and 1200 samples / 25 ms at 48 kHz. Build 133 measured Jazz Warm at +0.227 dB against the +0.25 dB low-level calibration target. “Égaliseur” remains fully visible at 75% scale.

## Build and verification

Configure CMake with JUCE 8.0.6 and build Release; run CTest. GitHub Actions performs both platform builds, tests, AU validation on macOS, and generates a SHA-256 manifest for the exact built plug-in bundles. Each artifact includes the manifest, source commit, run ID and binary architecture. Keep that artifact for packaging rather than recompiling. Manifests describe unsigned/pre-release binaries; later signing changes their hashes.

## Qualification status

Source build [149](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49351495534), commit `6f2c153c649991127f0e0aa72c4bccfa545164af`, passed all 57 tests on macOS and Windows. The independent VST3 host test rendered 522.5 Hz from the routed MIDI target at 100% on both platforms. Apple Audio Unit validation passed on macOS. Native French layout captures were reviewed on build 143.

The unsigned QA installers were assembled from the exact build 149 artifacts without recompiling. [Package run 49492537229](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49492537229) contains the macOS ARM64 PKG and Windows x64 EXE. [Qualification run 49492605921](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49492605921) verified the installer hashes, installed payloads and removal on temporary runners. The installed macOS AU also passed Apple validation.

These installers are unsigned and not notarized. Real DAW routing, live latency compensation, window behavior and listening on vocals remain pending in [the host checklist](docs/qa/1.0.2.md). Earlier signed installer qualification applies to v1.0.0 only. Windows EXE signing and macOS Intel delivery are not included. No commercial publication is implied.
