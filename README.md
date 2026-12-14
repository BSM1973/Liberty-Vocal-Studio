# Liberty Vocal Studio

Liberty Music Software — vocal multi-effects processor with 200 factory vocal chains across 16 genres, performance macros, dynamics, EQ, spatial effects, pitch analysis and Studio pitch correction.

## Version 1.0.2 — CI green, host qualification pending

- macOS Apple Silicon: AU and VST3; Windows x64: VST3.
- Record mode reports zero plugin latency and provides pitch analysis and MIDI monitoring. Studio mode enables pitch correction, optional adaptive formants and reports 25 ms at 48 kHz.
- Processing mode and formant changes are applied live without requiring the host to reinitialize the plug-in. Host latency is updated on the message thread; the audio thread applies the change at a block boundary.
- MIDI-directed correction supports the shifter's full octave range. MIDI must be routed to the plug-in by the host.
- The latest full source build (run 138) passed all 57 tests on Windows and macOS, with Apple Audio Unit validation on macOS. Build 133 measured Jazz Warm at +0.227 dB against the +0.25 dB low-level calibration target. The French navigation label is shortened to “Égaliseur” so it remains fully visible at 75% scale.

## Build and verification

Configure CMake with JUCE 8.0.6 and build Release; run CTest. GitHub Actions performs both platform builds, tests, AU validation on macOS, and generates a SHA-256 manifest for the exact built plug-in bundles. Each artifact includes the manifest, source commit, run ID and binary architecture. Keep that artifact for packaging rather than recompiling. Manifests describe unsigned/pre-release binaries; later signing changes their hashes.

## Qualification status

The v1.0.2 source build is green. The unsigned QA packages from source build 138 were built in [run 49287926420](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49287926420) and passed installation/removal qualification on both platforms in [run 49288004222](https://github.com/BSM1973/Liberty-Vocal-Studio/actions/runs/49288004222). They remain unsigned, not notarized, and for manual host testing only. Real DAW mode switching, MIDI routing, host latency compensation and vocal listening remain pending. Earlier signed installer qualification applies to v1.0.0 only and does not qualify v1.0.2. Windows EXE signing and macOS Intel delivery are not included. No commercial publication is implied.
