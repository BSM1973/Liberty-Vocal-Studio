# LIBERTY VOCAL STUDIO
Native vocal multi-effects, Liberty Music Software. Development targets: macOS ARM64 AU/VST3 and Windows x64 VST3.
## Visual reference
Eight owner-supplied screenshots are the design reference. Reconstruct the dark violet UI, exact hierarchy, tabs, rounded panels, color-coded controls and browser; replace the product title with LIBERTY VOCAL STUDIO. Reference canvas 1504 x 1011; no clipped controls or overlapping footer. Verify rendered native screenshots before claiming visual parity. Source screenshots are not included in this public commit.
## UI milestones
Home (eight macros, meters), Presets (three columns, search, genre and metadata filters, favorites, recent, user, assistant), FX Rack, Vocal EQ (eight bands and analyzer), Space & Width, Settings. Easy/Pro share state; Record/Studio report measured plugin delay.
## DSP milestones
Input/gate/EQ/de-esser/compression/saturation, pitch correction where latency allows, doubler/chorus/delay/reverb, output. Core Record mode targets zero added samples; end-to-end interface latency is separate. No lookahead in Record. Test 32/64/128/256/512 sample buffers and 44.1/48/88.2/96/176.4/192 kHz. No allocation, locks or I/O in the audio callback.
## Factory bank
Exactly 200 distinct chains: Trap 20, Hip-Hop 20, Drill 10, R&B 15, Pop 20, Rock 15, Metal 15, EDM 15, Soul/Gospel 10, Jazz 10, Acoustic/Folk 10, Reggae/Dancehall 10, Latin/Reggaeton 10, Cinematic/Ambient 10, Spoken Word 5, Creative 5. Each has metadata, real parameter states and gain compensation. Never claim the factory bank exists until built and validated.
## v0.1.0 scope
Native gain stage with smoothing, input/output peak telemetry, parameter state persistence, first Home layout scaffold, CI compilation and gain math test. Remaining vocal DSP, preset library, UI pages and visual parity are not implemented. Build and test status must be confirmed from CI. No commercial installer or signing in this phase.
## Public repository
Never commit signing credentials, certificates, tokens, private recordings or customer data. Verify JUCE licensing for commercial distribution before release.
