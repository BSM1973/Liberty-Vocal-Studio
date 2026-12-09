cmake_minimum_required(VERSION 3.22)
project(LibertyVocalStudio VERSION 0.5.4 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)
set(formats VST3)
if(APPLE)
  list(APPEND formats AU)
endif()
juce_add_plugin(LibertyVocalStudio
  COMPANY_NAME "Liberty Music Software"
  BUNDLE_ID com.libertymusicsoftware.vocalstudio
  PLUGIN_MANUFACTURER_CODE Lbms
  PLUGIN_CODE Lvst
  PRODUCT_NAME "LIBERTY VOCAL STUDIO"
  FORMATS ${formats}
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(LibertyVocalStudio PRIVATE Source/Plugin.cpp)
target_compile_definitions(LibertyVocalStudio PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(LibertyVocalStudio PRIVATE juce::juce_audio_utils juce::juce_dsp PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
enable_testing()
add_executable(GainTest Tests/GainTest.cpp)
target_include_directories(GainTest PRIVATE Source)
add_test(NAME GainTest COMMAND GainTest)

add_executable(LayoutTest Tests/LayoutTest.cpp)
target_include_directories(LayoutTest PRIVATE Source)
add_test(NAME LayoutTest COMMAND LayoutTest)

juce_add_console_app(NativeCapture PRODUCT_NAME "NativeCapture")
target_sources(NativeCapture PRIVATE Tests/NativeCapture.cpp)
target_compile_definitions(NativeCapture PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(NativeCapture PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME NativeCapture COMMAND NativeCapture "${CMAKE_BINARY_DIR}/native-captures")

juce_add_console_app(CoreTest PRODUCT_NAME "CoreTest")
target_sources(CoreTest PRIVATE Tests/CoreTest.cpp)
target_include_directories(CoreTest PRIVATE Source)
target_compile_definitions(CoreTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(CoreTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME CoreTest COMMAND CoreTest)

juce_add_console_app(AutomationTest PRODUCT_NAME "AutomationTest")
target_sources(AutomationTest PRIVATE Tests/AutomationTest.cpp)
target_compile_definitions(AutomationTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(AutomationTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME AutomationTest COMMAND AutomationTest)

add_executable(SpectrumTest Tests/SpectrumTest.cpp)
target_include_directories(SpectrumTest PRIVATE Source)
add_test(NAME SpectrumTest COMMAND SpectrumTest)
add_executable(TransitionTest Tests/TransitionTest.cpp)
target_include_directories(TransitionTest PRIVATE Source)
add_test(NAME TransitionTest COMMAND TransitionTest)

juce_add_console_app(StereoTest PRODUCT_NAME "StereoTest")
target_sources(StereoTest PRIVATE Tests/StereoTest.cpp)
target_compile_definitions(StereoTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(StereoTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME StereoTest COMMAND StereoTest)

juce_add_console_app(SpaceCoreTest PRODUCT_NAME "SpaceCoreTest")
target_sources(SpaceCoreTest PRIVATE Tests/SpaceCoreTest.cpp)
target_compile_definitions(SpaceCoreTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(SpaceCoreTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME SpaceCoreTest COMMAND SpaceCoreTest)

add_executable(SpaceTransitionTest Tests/SpaceTransitionTest.cpp)
target_include_directories(SpaceTransitionTest PRIVATE Source)
add_test(NAME SpaceTransitionTest COMMAND SpaceTransitionTest)

add_executable(RollingPitchTest Tests/RollingPitchTest.cpp)
target_include_directories(RollingPitchTest PRIVATE Source)
add_test(NAME RollingPitchTest COMMAND RollingPitchTest)

add_executable(MusicalCorrectionTest Tests/MusicalCorrectionTest.cpp)
target_include_directories(MusicalCorrectionTest PRIVATE Source)
add_test(NAME MusicalCorrectionTest COMMAND MusicalCorrectionTest)

juce_add_console_app(PitchModeTest PRODUCT_NAME "PitchModeTest")
target_sources(PitchModeTest PRIVATE Tests/PitchModeTest.cpp)
target_compile_definitions(PitchModeTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PitchModeTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PitchModeTest COMMAND PitchModeTest)

add_executable(MidiTargetTest Tests/MidiTargetTest.cpp)
target_include_directories(MidiTargetTest PRIVATE Source)
add_test(NAME MidiTargetTest COMMAND MidiTargetTest)

juce_add_console_app(PitchAutomationTest PRODUCT_NAME "PitchAutomationTest")
target_sources(PitchAutomationTest PRIVATE Tests/PitchAutomationTest.cpp)
target_compile_definitions(PitchAutomationTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PitchAutomationTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PitchAutomationTest COMMAND PitchAutomationTest)

juce_add_console_app(PitchAccuracyTest PRODUCT_NAME "PitchAccuracyTest")
target_sources(PitchAccuracyTest PRIVATE Tests/PitchAccuracyTest.cpp)
target_compile_definitions(PitchAccuracyTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PitchAccuracyTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PitchAccuracyTest COMMAND PitchAccuracyTest)

add_executable(FormantShiftTest Tests/FormantShiftTest.cpp)
target_include_directories(FormantShiftTest PRIVATE Source)
add_test(NAME FormantShiftTest COMMAND FormantShiftTest)

add_executable(VibratoControlTest Tests/VibratoControlTest.cpp)
target_include_directories(VibratoControlTest PRIVATE Source)
add_test(NAME VibratoControlTest COMMAND VibratoControlTest)

juce_add_console_app(PitchPrecision5Test PRODUCT_NAME "PitchPrecision5Test")
target_sources(PitchPrecision5Test PRIVATE Tests/PitchPrecision5Test.cpp)
target_compile_definitions(PitchPrecision5Test PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PitchPrecision5Test PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PitchPrecision5Test COMMAND PitchPrecision5Test)

add_executable(VoicedBlendTest Tests/VoicedBlendTest.cpp)
target_include_directories(VoicedBlendTest PRIVATE Source)
add_test(NAME VoicedBlendTest COMMAND VoicedBlendTest)

juce_add_console_app(PitchCpuTest PRODUCT_NAME "PitchCpuTest")
target_sources(PitchCpuTest PRIVATE Tests/PitchCpuTest.cpp)
target_compile_definitions(PitchCpuTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PitchCpuTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PitchCpuTest COMMAND PitchCpuTest)

add_executable(AdaptiveEnvelopeTest Tests/AdaptiveEnvelopeTest.cpp)
target_include_directories(AdaptiveEnvelopeTest PRIVATE Source)
add_test(NAME AdaptiveEnvelopeTest COMMAND AdaptiveEnvelopeTest)

add_executable(AdaptiveFormantShiftTest Tests/AdaptiveFormantShiftTest.cpp)
target_include_directories(AdaptiveFormantShiftTest PRIVATE Source)
add_test(NAME AdaptiveFormantShiftTest COMMAND AdaptiveFormantShiftTest)

juce_add_console_app(NativeFormantTest PRODUCT_NAME "NativeFormantTest")
target_sources(NativeFormantTest PRIVATE Tests/NativeFormantTest.cpp)
target_compile_definitions(NativeFormantTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(NativeFormantTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME NativeFormantTest COMMAND NativeFormantTest)

juce_add_console_app(FormantActivePrecisionTest PRODUCT_NAME "FormantActivePrecisionTest")
target_sources(FormantActivePrecisionTest PRIVATE Tests/FormantActivePrecisionTest.cpp)
target_compile_definitions(FormantActivePrecisionTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(FormantActivePrecisionTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME FormantActivePrecisionTest COMMAND FormantActivePrecisionTest)

juce_add_console_app(FormantActiveCpuTest PRODUCT_NAME "FormantActiveCpuTest")
target_sources(FormantActiveCpuTest PRIVATE Tests/FormantActiveCpuTest.cpp)
target_compile_definitions(FormantActiveCpuTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(FormantActiveCpuTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME FormantActiveCpuTest COMMAND FormantActiveCpuTest)

juce_add_console_app(ExtendedPitchPrecisionTest PRODUCT_NAME "ExtendedPitchPrecisionTest")
target_sources(ExtendedPitchPrecisionTest PRIVATE Tests/ExtendedPitchPrecisionTest.cpp)
target_compile_definitions(ExtendedPitchPrecisionTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(ExtendedPitchPrecisionTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME ExtendedPitchPrecisionTest COMMAND ExtendedPitchPrecisionTest)

juce_add_console_app(FormantActiveEnduranceTest PRODUCT_NAME "FormantActiveEnduranceTest")
target_sources(FormantActiveEnduranceTest PRIVATE Tests/FormantActiveEnduranceTest.cpp)
target_compile_definitions(FormantActiveEnduranceTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(FormantActiveEnduranceTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME FormantActiveEnduranceTest COMMAND FormantActiveEnduranceTest)

juce_add_console_app(PitchEnduranceTest PRODUCT_NAME "PitchEnduranceTest")
target_sources(PitchEnduranceTest PRIVATE Tests/PitchEnduranceTest.cpp)
target_compile_definitions(PitchEnduranceTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PitchEnduranceTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PitchEnduranceTest COMMAND PitchEnduranceTest)

set_tests_properties(FormantActiveEnduranceTest PitchEnduranceTest PROPERTIES TIMEOUT 3600)

add_executable(EqResponseTest Tests/EqResponseTest.cpp)
target_include_directories(EqResponseTest PRIVATE Source)
add_test(NAME EqResponseTest COMMAND EqResponseTest)

juce_add_console_app(FormantExtendedPrecisionTest PRODUCT_NAME "FormantExtendedPrecisionTest")
target_sources(FormantExtendedPrecisionTest PRIVATE Tests/FormantExtendedPrecisionTest.cpp)
target_compile_definitions(FormantExtendedPrecisionTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(FormantExtendedPrecisionTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME FormantExtendedPrecisionTest COMMAND FormantExtendedPrecisionTest)

add_executable(FactoryBankTest Tests/FactoryBankTest.cpp)
target_include_directories(FactoryBankTest PRIVATE Source)
add_test(NAME FactoryBankTest COMMAND FactoryBankTest)

juce_add_console_app(FactoryBankNativeTest PRODUCT_NAME "FactoryBankNativeTest")
target_sources(FactoryBankNativeTest PRIVATE Tests/FactoryBankNativeTest.cpp)
target_include_directories(FactoryBankNativeTest PRIVATE Source)
target_compile_definitions(FactoryBankNativeTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(FactoryBankNativeTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME FactoryBankNativeTest COMMAND FactoryBankNativeTest)

add_executable(PresetQueryTest Tests/PresetQueryTest.cpp)
target_include_directories(PresetQueryTest PRIVATE Source)
add_test(NAME PresetQueryTest COMMAND PresetQueryTest)

juce_add_console_app(PresetBrowserNativeTest PRODUCT_NAME "PresetBrowserNativeTest")
target_sources(PresetBrowserNativeTest PRIVATE Tests/PresetBrowserNativeTest.cpp)
target_include_directories(PresetBrowserNativeTest PRIVATE Source)
target_compile_definitions(PresetBrowserNativeTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(PresetBrowserNativeTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME PresetBrowserNativeTest COMMAND PresetBrowserNativeTest)

add_executable(FormantAcousticMetricsTest Tests/FormantAcousticMetricsTest.cpp)
target_include_directories(FormantAcousticMetricsTest PRIVATE Source)
add_test(NAME FormantAcousticMetricsTest COMMAND FormantAcousticMetricsTest)

juce_add_console_app(UserBankTest PRODUCT_NAME "UserBankTest")
target_sources(UserBankTest PRIVATE Tests/UserBankTest.cpp)
target_include_directories(UserBankTest PRIVATE Source)
target_compile_definitions(UserBankTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(UserBankTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME UserBankTest COMMAND UserBankTest)

juce_add_console_app(UserBankFileTest PRODUCT_NAME "UserBankFileTest")
target_sources(UserBankFileTest PRIVATE Tests/UserBankFileTest.cpp)
target_include_directories(UserBankFileTest PRIVATE Source)
target_compile_definitions(UserBankFileTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(UserBankFileTest PRIVATE LibertyVocalStudio juce::juce_audio_utils)
add_test(NAME UserBankFileTest COMMAND UserBankFileTest)
