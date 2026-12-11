# Liberty Vocal Studio

Liberty Music Software — vocal multi-effects processor with 200 factory vocal chains across 16 genres, eight performance macros, dynamics, EQ, spatial effects, pitch analysis and Studio pitch correction.

## Release candidate 0.9.0

- macOS Apple Silicon: AU and VST3; Windows x64: VST3.
- Record: no reported plugin latency, pitch analysis only. Studio: pitch correction, optional adaptive formants, 25 ms reported latency. Changing mode or adaptive formants requires host reinitialization.
- 97 parameters (95 automatable), project-local user chains, favorites and recent history.
- Native processor and independent VST3 host tests; Apple AU validation in CI.

## Build and verification

Configure CMake with JUCE 8.0.6 and build Release; run CTest. GitHub Actions performs both platform builds, tests, AU validation on macOS, and generates a SHA-256 manifest for the exact built plugin bundles. The artifact includes the manifest, source commit, run ID and binary architecture. Keep that artifact for packaging rather than recompiling. Manifests describe unsigned/pre-release binaries; later signing changes their hashes.

## Outstanding release gates

Real vocal corpus listening, actual DAW sessions, physical low-buffer realtime testing, final visual review, installer creation, signing/notarization and installation/uninstallation tests are not yet certified. This is a candidate, not an approved commercial release.
