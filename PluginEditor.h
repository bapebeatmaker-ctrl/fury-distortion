#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "CustomLook.h"

class FuryDistortionAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    FuryDistortionAudioProcessorEditor (FuryDistortionAudioProcessor&);
    ~FuryDistortionAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void selectMode(int idx);

    FuryDistortionAudioProcessor& audioProcessor;
    FuryLookAndFeel furyLook;

    juce::OwnedArray<juce::TextButton> modeButtons;
    juce::Slider driveSlider, p1Slider, p2Slider, outSlider;
    juce::Label driveLabel, p1Label, p2Label, outLabel;
    juce::Label p1SubLabel, p2SubLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAtt, p1Att, p2Att, outAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FuryDistortionAudioProcessorEditor)
};
