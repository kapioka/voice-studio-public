# Validation — v0.1.0 preview

Automated native tests include 44.1/48/96 kHz, multiple block sizes, mono/stereo, synthetic noise/speech, signal changes from all eleven processors, latency reporting, limiter sample peak, startup mute, preset and bank round trips, and loading the actual VST3 in an independent JUCE test host. The native UI is rendered using a synthetic audio-device selector and exact parameter labels. See the release validation evidence for the clean distribution build.

Live microphone quality, all hardware drivers and individual OBS/DAW compatibility are not guaranteed; test privately before broadcasting. Noise reduction is adaptive spectral reduction, not a commercial-model equivalent.
