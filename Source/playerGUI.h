#pragma once						// PlayerGUI.h
#include <JuceHeader.h>
#include "PlayerAudio.h"
using namespace juce;
using namespace std;
class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener,
    public juce ::Timer
{
public:
    PlayerGUI();
    ~PlayerGUI() override;

    void resized() override;
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void releaseResources();
    void paint(juce::Graphics& g) override;
    // Listeners
   
   
    // Timer
    void timerCallback() override;
    PlayerAudio& getAudioSource() { return playerAudio; }
    void setGain(float g) { playerAudio.setGain(g); }

private:
    PlayerAudio playerAudio;
    PlayerAudio playerAudio2;
    juce::Array<juce::File>playlistFiles;
    int currentFileIndex = 0;
    double loopA = -1.0;
    double loopB = -1.0;  
    bool loopingOn = false;
    // GUI elements
    juce::TextButton loadButton{ "Load File" };  
    juce::TextButton restartButton{ "Restart" };
    juce::TextButton stopButton{ "Stop" };
    juce::TextButton playButton{ "play" };
    juce::TextButton muteButton{ "mute" };
    juce::TextButton goToStarButton{ ">|" };
    juce::TextButton goToEndButton{ "|<" };
    juce::TextButton nextButton{ "next" };
    juce::TextButton prevButton{ "prev" };
    juce::TextButton setALoopButton{ "setA" };
    juce::TextButton setBLoopButton{ "setB" };
    juce::TextButton forwardButton{ ">> 10s" };
    juce::TextButton backwardButton{ "<< 10s" };
    juce::Slider volumeSlider;
    Slider speedSlider;
    juce::Label titleLabel;
    juce::Label artistLabel;
    juce::Label albumLabel;
    juce::Label yearLabel;
    juce::Slider positionSlider;
    juce::Label currentTimeLabel;
    juce::Label totalTimeLebel;
    juce::TextButton addMarkerButton{ "Add Marker" };
    juce::TextButton nextMarkerButton{ "Next Marker" };
    juce::TextButton prevMarkerButton{ "Prev Marker" };
    std::vector<double> markers;
    int currentMarkerIndex = -1;
   
    juce::TextButton loadButton2{ "Load 2" };
    juce::TextButton playButton2{ "Play 2" };
    juce::Slider volumeSlider2;

    std::unique_ptr<juce::FileChooser> fileChooser;

    // Event handlers
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

   

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};