#include "MainComponent.h"

MainComponent::MainComponent()
{
    addAndMakeVisible(player1);
    addAndMakeVisible(player2);
    
    volumeSlider1.setRange(0.0, 1.0);
    volumeSlider1.setValue(0.8);
    volumeSlider1.setSliderStyle(juce::Slider::LinearHorizontal);
    volumeSlider1.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    volumeSlider1.addListener(this);
    addAndMakeVisible(volumeSlider1);

    
    volumeSlider2.setRange(0.0, 1.0);
    volumeSlider2.setValue(0.8);
    volumeSlider2.setSliderStyle(juce::Slider::LinearHorizontal);
    volumeSlider2.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    volumeSlider2.addListener(this);
    addAndMakeVisible(volumeSlider2);

    setSize(900, 400);
    setAudioChannels(2, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{ 
    mixer.addInputSource(&player1.getAudioSource(), false);
    mixer.addInputSource(&player2.getAudioSource(), false);

    
    mixer.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    mixer.getNextAudioBlock(bufferToFill);
}

void MainComponent::releaseResources()
{
    mixer.releaseResources();
    mixer.removeAllInputs();
}


void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(10); 
    int halfWidth = area.getWidth() / 2;      
    auto leftArea = area.removeFromLeft(halfWidth);
    player1.setBounds(leftArea.reduced(10, 10));
    volumeSlider1.setBounds(leftArea.removeFromBottom(30).reduced(10, 0));
    player2.setBounds(area.reduced(10, 10));
    volumeSlider2.setBounds(area.removeFromBottom(30).reduced(10, 0));
}



void MainComponent::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider1)
        player1.setGain((float)volumeSlider1.getValue());
    else if (slider == &volumeSlider2)
        player2.setGain((float)volumeSlider2.getValue());
}


