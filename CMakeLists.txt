cmake_minimum_required(VERSION 3.22)
project(VoiceStudio VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "" FORCE)
set(VOICE_STUDIO_JUCE_DIR "" CACHE PATH "Optional clean pinned JUCE source")
if(VOICE_STUDIO_JUCE_DIR)
  add_subdirectory("${VOICE_STUDIO_JUCE_DIR}" juce)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG a8ae6edda6d3be78a139ec5e429dc57ef047e82a)
  FetchContent_MakeAvailable(JUCE)
endif()
juce_add_plugin(VoiceStudio
 COMPANY_NAME "Kapioka"
 BUNDLE_ID "com.kapioka.voicestudio"
 PLUGIN_MANUFACTURER_CODE Kpio
 PLUGIN_CODE Vst1
 FORMATS VST3
 PRODUCT_NAME "Voice Studio"
 IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
 COPY_PLUGIN_AFTER_BUILD FALSE
 VST3_CATEGORIES Fx Dynamics)
target_sources(VoiceStudio PRIVATE src/Plugin.cpp src/Editor.cpp src/Parameters.h src/Dsp.h)
target_compile_definitions(VoiceStudio PUBLIC JUCE_DISPLAY_SPLASH_SCREEN=0 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(VoiceStudio PRIVATE juce::juce_audio_utils juce::juce_dsp PUBLIC juce::juce_recommended_config_flags)
juce_add_console_app(VoiceStudioTests PRODUCT_NAME "Voice Studio Native Tests")
target_sources(VoiceStudioTests PRIVATE tests/Test.cpp src/Plugin.cpp src/Editor.cpp)
target_compile_definitions(VoiceStudioTests PRIVATE JUCE_DISPLAY_SPLASH_SCREEN=0 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_PLUGINHOST_VST3=1)
target_link_libraries(VoiceStudioTests PRIVATE juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
enable_testing()
add_test(NAME VoiceStudioTests COMMAND VoiceStudioTests "${CMAKE_BINARY_DIR}/VoiceStudio_artefacts/Release/VST3/Voice Studio.vst3")


if(MSVC)
  target_compile_options(VoiceStudio PRIVATE /utf-8)
  target_compile_options(VoiceStudioTests PRIVATE /utf-8)
endif()

juce_add_gui_app(VoiceStudioApp PRODUCT_NAME "Voice Studio" COMPANY_NAME "Kapioka" BUNDLE_ID "com.kapioka.voicestudio.app")
target_sources(VoiceStudioApp PRIVATE src/Standalone.cpp src/Plugin.cpp src/Editor.cpp)
target_compile_definitions(VoiceStudioApp PRIVATE JUCE_DISPLAY_SPLASH_SCREEN=0 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(VoiceStudioApp PRIVATE juce::juce_audio_utils juce::juce_dsp juce::juce_recommended_config_flags)
set(VOICE_STUDIO_ASIO_DIR "" CACHE PATH "Optional Steinberg ASIO SDK source, GPLv3 alternative")
if(WIN32 AND VOICE_STUDIO_ASIO_DIR)
 target_include_directories(VoiceStudioApp PRIVATE "${VOICE_STUDIO_ASIO_DIR}/common")
 target_compile_definitions(VoiceStudioApp PRIVATE JUCE_ASIO=1)
endif()
if(MSVC)
 target_compile_options(VoiceStudioApp PRIVATE /utf-8)
endif()
