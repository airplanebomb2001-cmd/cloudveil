#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class CloudveilAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit CloudveilAudioProcessorEditor(CloudveilAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    CloudveilAudioProcessor& processor;
    juce::Slider space, tone;
    juce::Label title, subtitle, spaceLabel, toneLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> spaceAttachment, toneAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CloudveilAudioProcessorEditor)
};
