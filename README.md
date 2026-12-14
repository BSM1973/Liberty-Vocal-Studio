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

The v1.0.2 source build 143 is green. The unsigned QA installers were built from it in [package run 49319213140](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49319213140). Windows installation, exact VST3 payload comparison and uninstallation, plus macOS package integrity, exact AU/VST3 payload comparison, AU validation and removal passed on ephemeral runners in [qualification run 49319325070](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49319325070). The installers remain unsigned and not notarized, and are for manual host testing only. Real DAW mode switching, MIDI routing, host latency compensation and vocal listening remain pending. Earlier signed installer qualification applies to v1.0.0 only and does not qualify v1.0.2. Windows EXE signing and macOS Intel delivery are not included. No commercial publication is implied.
