# Native distribution validation — v0.1.0

- Fresh Windows x64 compilation from the clean, corresponding source tree, with bundled JUCE and ASIO source; no original runtime settings or development history.
- Native automated checks: **604 passed, 0 failed**. Includes real loading of the built VST3 in a separate test host, stereo/mono signal paths, limiter, state, preset bank, startup mute, processing, synthetic audio device selector and real component screenshots.
- Synthetic performance: All modules stereo 48k/128, process p50 0.8237 ms p95 1.0179 ms max 1.7541 ms; block 2.667 ms. Not a performance guarantee.
- Windows standalone SHA-256: `3cf5fc3e62dde45ba304cb403b747cb22a2b7fd2c9b1f027ddb61cd0c1110c8e`. VST3 module SHA-256: `615d9a12c20278832801f5bc8658a50c70b4b4e7912c5bcc66e88048fb8a1d0f`. Neither binary includes the scanned private username/hostname markers; no PDB, credentials, settings or personal audio are shipped.
- Real microphone/specific OBS and DAW interoperability remains unverified. Screenshots use a fabricated device and preset state. This is a preview release.
