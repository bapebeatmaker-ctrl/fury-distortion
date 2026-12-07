cmake_minimum_required(VERSION 3.15)
project(FuryDistortion VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY "https://github.com${CMAKE_MATCH_0}/juce-framework/JUCE.git"
    GIT_TAG 7.0.12
)
FetchContent_MakeAvailable(JUCE)

juce_set_vst2_sdk_path(${CMAKE_CURRENT_SOURCE_DIR}/vst2sdk)

juce_add_plugin(FuryDistortion
    COMPANY_NAME "FuryAudio"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Fury
    PLUGIN_CODE FrDs
    FORMATS VST
    PRODUCT_NAME "FuryDistortion"
)

juce_generate_juce_header(FuryDistortion)

target_sources(FuryDistortion PRIVATE
    PluginProcessor.cpp
    PluginEditor.cpp
)

target_compile_definitions(FuryDistortion PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(FuryDistortion PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
)
