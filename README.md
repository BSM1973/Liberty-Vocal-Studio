# Liberty Vocal Studio

Liberty Music Software — vocal multi-effects processor with 200 factory vocal chains across 16 genres, eight performance macros, dynamics, EQ, spatial effects, pitch analysis and Studio pitch correction.

## Version 1.0.0 — release candidate

- macOS Apple Silicon: AU and VST3; Windows x64: VST3.
- Record: no reported plugin latency, pitch analysis only. Studio: pitch correction, optional adaptive formants, 25 ms reported latency. Changing mode or adaptive formants requires host reinitialization.
- 97 parameters (95 automatable), project-local user chains, favorites and recent history.
- Native processor and independent VST3 host tests; Apple AU validation in CI.

## Build and verification

Configure CMake with JUCE 8.0.6 and build Release; run CTest. GitHub Actions performs both platform builds, tests, AU validation on macOS, and generates a SHA-256 manifest for the exact built plugin bundles. The artifact includes the manifest, source commit, run ID and binary architecture. Keep that artifact for packaging rather than recompiling. Manifests describe unsigned/pre-release binaries; later signing changes their hashes.

## Release status

The 0.9.3 technical Gold Master passed compilation, regression tests, Apple notarization and final installer qualification. Version 1.0.0 changes the binary version only; its own green build, frozen packaging, signing and installation qualification must be completed before distribution. Manual DAW visual and real vocal listening acceptance remain pending. Windows EXE signing and macOS Intel delivery are not included. No commercial publication is implied.
