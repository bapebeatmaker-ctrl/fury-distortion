#include "PluginProcessor.h"
#include "PluginEditor.h"

FuryDistortionAudioProcessorEditor::FuryDistortionAudioProcessorEditor (FuryDistortionAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (780, 440);
    setLookAndFeel(&furyLook);

    const char* names[] = { "OVERDRIVE", "DISTORTION", "FUZZ", "TUBE", "TAPE", "FEEDBACK", "MODULATE", "WARP", "DIGITAL", "SCREAM" };
    for (int i = 0; i < 10; ++i) {
        auto* btn = modeButtons.add(new juce::TextButton(names[i]));
        btn->setClickingTogglesState(false);
        btn->onClick = [this, i] { selectMode(i); };
        addAndMakeVisible(btn);
    }

    auto initKnob = [this](juce::Slider& s, juce::Label& l, const juce::String& title) {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(s);
        l.setText(title, juce::dontSendNotification);
        l.setJustificationType(juce::Justification::centred);
        l.setFont(juce::Font(17.0f, juce::Font::bold));
        l.setColour(juce::Label::textColourId, juce::Colour(0xffd4d4d8));
        addAndMakeVisible(l);
    };

    initKnob(driveSlider, driveLabel, "DRIVE");
    initKnob(p1Slider, p1Label, "P1");
    initKnob(p2Slider, p2Label, "P2");
    initKnob(outSlider, outLabel, "OUTPUT");

    for (auto* sub : { &p1SubLabel, &p2SubLabel }) {
        sub->setJustificationType(juce::Justification::centred);
        sub->setFont(juce::Font(11.0f, juce::Font::bold));
        sub->setColour(juce::Label::textColourId, juce::Colour(0xffef4444));
        addAndMakeVisible(sub);
    }

    driveAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "DRIVE", driveSlider);
    p1Att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "P1", p1Slider);
    p2Att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "P2", p2Slider);
    outAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "OUTPUT", outSlider);

    startTimerHz(15);
}

FuryDistortionAudioProcessorEditor::~FuryDistortionAudioProcessorEditor() { setLookAndFeel(nullptr); }

void FuryDistortionAudioProcessorEditor::selectMode(int idx) {
    if (auto* param = audioProcessor.apvts.getParameter("MODE"))
        param->setValueNotifyingHost(param->convertTo0to1((float)idx));
}

void FuryDistortionAudioProcessorEditor::timerCallback() {
    int m = (int)*audioProcessor.apvts.getRawParameterValue("MODE");
    for (int i = 0; i < 10; ++i) modeButtons[i]->setToggleState(i == m, juce::dontSendNotification);
    const char* p1T[] = { "ASYMMETRY", "LOW CUT", "GATE", "BIAS", "WARMTH", "FEEDBACK", "FREQ", "FOLDS", "DOWNSAMPLE", "RES FREQ" };
    const char* p2T[] = { "TONE", "HIGH CUT", "OCTAVE", "SAG", "SUB BOOST", "RESONANCE", "FM DEPTH", "SYMMETRY", "BITS", "SCREAM" };
    if (m >= 0 && m < 10) {
        p1SubLabel.setText(p1T[m], juce::dontSendNotification);
        p2SubLabel.setText(p2T[m], juce::dontSendNotification);
    }
}

void FuryDistortionAudioProcessorEditor::paint (juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff111113));
    juce::Random rng(42);
    g.setColour(juce::Colour(0x18ffffff));
    for (int i = 0; i < 140; ++i)
        g.drawLine(rng.nextFloat() * 780, rng.nextFloat() * 440, rng.nextFloat() * 780, rng.nextFloat() * 440, 0.8f);

    g.setColour(juce::Colour(0xffdc2626));
    juce::Path slash;
    slash.addTriangle(0, 220, 120, 440, 0, 440);
    slash.addTriangle(520, 440, 680, 290, 600, 440);
    slash.addTriangle(660, 110, 780, 20, 780, 65);
    g.fillPath(slash);

    g.setColour(juce::Colour(0xffef4444));
    g.setFont(juce::Font("Impact", 68.0f, juce::Font::bold | juce::Font::italic));
    g.drawText("FURY", 0, 14, 780, 72, juce::Justification::centred);
    g.setColour(juce::Colour(0xffe4e4e7));
    g.setFont(juce::Font("Impact", 26.0f, juce::Font::bold | juce::Font::italic));
    g.drawText("DISTORTION", 0, 82, 780, 32, juce::Justification::centred);
}

void FuryDistortionAudioProcessorEditor::resized() {
    int bx = 30, bw = 72;
    for (int i = 0; i < 10; ++i) modeButtons[i]->setBounds(bx + i * bw, 134, bw - 2, 34);

    driveSlider.setBounds(65, 195, 165, 165); driveLabel.setBounds(65, 362, 165, 24);
    p1Slider.setBounds(265, 208, 140, 140);   p1Label.setBounds(265, 355, 140, 22); p1SubLabel.setBounds(265, 377, 140, 16);
    p2Slider.setBounds(435, 208, 140, 140);   p2Label.setBounds(435, 355, 140, 22); p2SubLabel.setBounds(435, 377, 140, 16);
    outSlider.setBounds(605, 208, 140, 140);  outLabel.setBounds(605, 355, 140, 22);
}
