#include "PluginEditor.h"

CloudveilAudioProcessorEditor::CloudveilAudioProcessorEditor(CloudveilAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(520, 340);
    title.setText("C L O U D V E I L", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(27.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xffe9e2ff));
    addAndMakeVisible(title);
    subtitle.setText("ATMOSPHERIC SYNTH  /  VST3", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff9c8ebc));
    addAndMakeVisible(subtitle);

    for (auto* s : { &space, &tone })
    {
        s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 20);
        s->setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffa98bff));
        s->setColour(juce::Slider::thumbColourId, juce::Colour(0xffe8ddff));
        addAndMakeVisible(*s);
    }
    spaceLabel.setText("SPACE", juce::dontSendNotification);
    toneLabel.setText("TONE", juce::dontSendNotification);
    for (auto* l : { &spaceLabel, &toneLabel })
    {
        l->setJustificationType(juce::Justification::centred);
        l->setColour(juce::Label::textColourId, juce::Colour(0xffc9b9ed));
        addAndMakeVisible(*l);
    }
    spaceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "space", space);
    toneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "tone", tone);
}

void CloudveilAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff100d1b));
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff292044), 0, 0, juce::Colour(0xff100d1b), 520, 340, false));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(8), 18.0f);
    g.setColour(juce::Colour(0xff66518e));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8), 18.0f, 1.0f);
    g.setColour(juce::Colour(0x227e69b5));
    for (int i = 0; i < 9; ++i)
        g.drawHorizontalLine(190 + i * 13, 30.0f, 490.0f);
}

void CloudveilAudioProcessorEditor::resized()
{
    title.setBounds(30, 24, 460, 42);
    subtitle.setBounds(32, 66, 460, 20);
    space.setBounds(105, 115, 130, 145);
    tone.setBounds(285, 115, 130, 145);
    spaceLabel.setBounds(105, 258, 130, 22);
    toneLabel.setBounds(285, 258, 130, 22);
}
