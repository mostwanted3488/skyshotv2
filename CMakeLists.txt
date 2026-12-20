cmake_minimum_required(VERSION 3.22)
project(SkyshotV2 VERSION 2.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(SkyshotV2
    COMPANY_NAME "BUY OR BE A LOSER"
    BUNDLE_ID com.buyorbealoser.skyshotv2
    PLUGIN_MANUFACTURER_CODE Bobl
    PLUGIN_CODE Sky2
    FORMATS VST3
    PRODUCT_NAME "SKYSHOT 2.0"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    NEEDS_WEBVIEW2 TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE)

# Le jeu (HTML, images, sons) est embarqué dans le plugin : aucun fichier à installer à côté
juce_add_binary_data(SkyshotGame
    SOURCES
        game/index.html
        game/2ho.webp game/osama.webp game/apollo.webp game/che.webp game/fl.webp game/hs5.webp game/nett.webp game/pote.webp
        game/sfx/deagle.mp3 game/sfx/deaglecock.mp3 game/sfx/hit.mp3
        game/sfx/m4.mp3 game/sfx/m4reload.mp3 game/sfx/m82.mp3)

target_sources(SkyshotV2 PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)

target_compile_definitions(SkyshotV2 PUBLIC
    JUCE_WEB_BROWSER=1
    JUCE_USE_CURL=0
    JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(SkyshotV2
    PRIVATE
        SkyshotGame
        juce::juce_audio_utils
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
