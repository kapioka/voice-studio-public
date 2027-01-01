# Build from source (Windows x64)

Requirements: CMake 3.22+, Ninja, Visual Studio 2022 Build Tools with C++ and Windows SDK (MSVC or clang-cl), C++20. No paid API or cloud service is required.

Use the complete source archive from the v0.1.0 release to reproduce the supplied ASIO-capable build. Extract the archive, open an x64 Native Tools command prompt, and run from the VoiceStudio source folder:

```cmd
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DVOICE_STUDIO_JUCE_DIR=third_party/juce -DVOICE_STUDIO_ASIO_DIR=third_party/asio-sdk
cmake --build build --parallel 4 --target VoiceStudio_VST3 VoiceStudioApp VoiceStudioTests
ctest --test-dir build --output-on-failure
```

The Git repository alone can also fetch pinned JUCE automatically via CMake; to build ASIO support provide the pinned SDK path. See `dependencies.json`. `JUCE_BUILD_EXAMPLES` and `JUCE_BUILD_EXTRAS` are deliberately disabled. Unused demos, art assets, and examples are not part of the corresponding source archive. `third_party/` contains the required build source trees and license notices.

Artifacts: `build/VoiceStudioApp_artefacts/Release/Voice Studio.exe`, `build/VoiceStudio_artefacts/Release/VST3/Voice Studio.vst3`. Tests render an isolated synthetic device and load VST3 with a test host. For optional synthetic speech measurements: run `tools/create-speech-fixture.ps1` to a new file and set `VOICE_STUDIO_SPEECH_FIXTURE` to that file. Set `VOICE_STUDIO_PREVIEWS` to a new directory for native UI screenshots. Real mic/OBS/DAW tests are separate.

Source and binary licensing: GPL-3.0-only, see LICENSE and NOTICE.md. Third-party license headers and notices remain unchanged.
