#pragma once
#include <JuceHeader.h>
#include "PlayerGUI.h"
#include"playerAudio.h"
class MainComponent : public juce::AudioAppComponent, public juce::Slider::Listener
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;
    void resized() override;
    void sliderValueChanged(juce::Slider* slider);

private:
    juce::MixerAudioSource mixer;
    PlayerGUI player1; 
    PlayerGUI player2;
    juce::Slider volumeSlider1;
    juce::Slider volumeSlider2;

    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
