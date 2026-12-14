# Liberty Vocal Studio

Liberty Music Software — vocal multi-effects processor with 200 factory vocal chains across 16 genres, performance macros, dynamics, EQ, spatial effects, pitch analysis and Studio pitch correction.

## Version 1.0.2 — CI green, host qualification pending

- macOS Apple Silicon: AU and VST3; Windows x64: VST3.
- Record mode reports zero plugin latency and provides pitch analysis and MIDI monitoring. Studio mode enables pitch correction, optional adaptive formants and reports 25 ms at 48 kHz.
- Processing mode and formant changes are applied live without requiring the host to reinitialize the plug-in. Host latency is updated on the message thread; the audio thread applies the change at a block boundary.
- MIDI-directed correction supports the shifter's full octave range. MIDI must be routed to the plug-in by the host.
- The latest main build (run 129) passed macOS and Windows builds, tests and macOS Audio Unit validation.

## Build and verification

Configure CMake with JUCE 8.0.6 and build Release; run CTest. GitHub Actions performs both platform builds, tests, AU validation on macOS, and generates a SHA-256 manifest for the exact built plug-in bundles. Each artifact includes the manifest, source commit, run ID and binary architecture. Keep that artifact for packaging rather than recompiling. Manifests describe unsigned/pre-release binaries; later signing changes their hashes.

## Qualification status

The v1.0.2 CI build is green. Live mode switching and MIDI octave rendering have automated tests, but visual inspection and real vocal listening in actual AU/VST3 hosts remain pending. Follow [the v1.0.2 host qualification checklist](docs/qa/1.0.2.md) and record results before preparing a commercial package. Earlier installer qualification applies to v1.0.0 only; it does not qualify v1.0.2. Windows EXE signing and macOS Intel delivery are not included. No commercial publication is implied.
