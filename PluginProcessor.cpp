#include "PluginProcessor.h"
#include "PluginEditor.h"

FuryDistortionAudioProcessor::FuryDistortionAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
}

FuryDistortionAudioProcessor::~FuryDistortionAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout FuryDistortionAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    juce::StringArray modes {
        "OVERDRIVE", "DISTORTION", "FUZZ", "TUBE", "TAPE",
        "FEEDBACK", "MODULATE", "WARP", "DIGITAL", "SCREAM"
    };
    params.push_back(std::make_unique<juce::AudioParameterChoice>("MODE", "Algorithm", modes, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("DRIVE", "Drive", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("P1", "P1", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("P2", "P2", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("OUTPUT", "Output", -24.0f, 12.0f, 0.0f));
    return { params.begin(), params.end() };
}

void FuryDistortionAudioProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = sampleRate;
    dsp[0].reset();
    dsp[1].reset();
}

void FuryDistortionAudioProcessor::releaseResources() {}

bool FuryDistortionAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void FuryDistortionAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    int mode = (int)*apvts.getRawParameterValue("MODE");
    float drive = *apvts.getRawParameterValue("DRIVE");
    float p1 = *apvts.getRawParameterValue("P1");
    float p2 = *apvts.getRawParameterValue("P2");
    float outGain = juce::Decibels::decibelsToGain((float)*apvts.getRawParameterValue("OUTPUT"));

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        int cIdx = ch < 2 ? ch : 1;
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            data[i] = dsp[cIdx].process(data[i], mode, drive, p1, p2, currentSampleRate) * outGain;
    }
}

juce::AudioProcessorEditor* FuryDistortionAudioProcessor::createEditor()
{
    return new FuryDistortionAudioProcessorEditor (*this);
}

void FuryDistortionAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void FuryDistortionAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new FuryDistortionAudioProcessor();
}
