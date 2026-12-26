#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
class CloudVoice final : public juce::SynthesiserVoice
{
public:
    bool canPlaySound(juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<juce::SynthesiserSound*>(sound) != nullptr;
    }

    void startNote(int midiNote, float velocity, juce::SynthesiserSound*, int) override
    {
        frequency = juce::MidiMessage::getMidiNoteInHertz(midiNote);
        level = velocity * 0.12f;
        phase = 0.0;
        angleDelta = juce::MathConstants<double>::twoPi * frequency / getSampleRate();
        envelope = 0.0f;
        releasing = false;
    }

    void stopNote(float, bool allowTailOff) override
    {
        if (allowTailOff) releasing = true;
        else clearCurrentNote();
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

    void renderNextBlock(juce::AudioBuffer<float>& output, int start, int count) override
    {
        if (angleDelta == 0.0) return;
        auto attack = 0.0015f;
        auto release = 0.9992f;
        for (int i = 0; i < count; ++i)
        {
            if (releasing) envelope *= release;
            else envelope = juce::jmin(1.0f, envelope + attack);
            if (releasing && envelope < 0.0005f) { clearCurrentNote(); break; }

            auto fundamental = (float) std::sin(phase);
            auto airy = (float) std::sin(phase * 2.003) * 0.22f;
            auto sample = (fundamental + airy) * level * envelope;
            phase += angleDelta;
            if (phase >= juce::MathConstants<double>::twoPi)
                phase -= juce::MathConstants<double>::twoPi;
            for (int ch = 0; ch < output.getNumChannels(); ++ch)
                output.addSample(ch, start + i, sample);
        }
    }

private:
    double phase = 0.0, angleDelta = 0.0, frequency = 440.0;
    float level = 0.0f, envelope = 0.0f;
    bool releasing = false;
};

class CloudSound final : public juce::SynthesiserSound
{
public:
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};
}

CloudveilAudioProcessor::CloudveilAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    for (int i = 0; i < 16; ++i) synth.addVoice(new CloudVoice());
    synth.addSound(new CloudSound());
}

juce::AudioProcessorValueTreeState::ParameterLayout CloudveilAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("space", "Space", 0.0f, 0.9f, 0.35f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("tone", "Tone", 0.0f, 1.0f, 0.55f));
    return layout;
}

void CloudveilAudioProcessor::prepareToPlay(double sampleRate, int)
{
    synth.setCurrentPlaybackSampleRate(sampleRate);
    juce::Reverb::Parameters p;
    p.roomSize = 0.82f; p.damping = 0.42f; p.wetLevel = 0.35f; p.dryLevel = 0.8f;
    reverb.setParameters(p);
}

void CloudveilAudioProcessor::releaseResources() {}
bool CloudveilAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void CloudveilAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    synth.renderNextBlock(buffer, midi, 0, buffer.getNumSamples());

    auto space = parameters.getRawParameterValue("space")->load();
    auto tone = parameters.getRawParameterValue("tone")->load();
    juce::Reverb::Parameters p;
    p.roomSize = 0.65f + space * 0.3f;
    p.damping = 0.2f + tone * 0.65f;
    p.wetLevel = space * 0.65f;
    p.dryLevel = 0.85f;
    reverb.setParameters(p);
    reverb.processStereo(buffer.getWritePointer(0),
                         buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : buffer.getWritePointer(0),
                         buffer.getNumSamples());
}

juce::AudioProcessorEditor* CloudveilAudioProcessor::createEditor()
{
    return new CloudveilAudioProcessorEditor(*this);
}
void CloudveilAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}
void CloudveilAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CloudveilAudioProcessor();
}
