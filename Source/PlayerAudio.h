#pragma once // PlayerAudio.h
#include <JuceHeader.h>
class PlayerAudio:public juce::Timer,public juce::AudioSource
{
public:
	PlayerAudio();
	~PlayerAudio();
	void prepareToPlay(int samplesPerBlockExpected, double sampleRate)override;
	void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)override;
	void releaseResources()override;
	bool loadFile(const juce::File& file);
	void play();
	void stop();
	void setGain(float gain);
	void setPosition(double pos);
	double getPosition() const;
	double getLength() const;
	void checkForLoop();
	void setSpeed(double ratio);
	double getCurrentPosition() const;
	double getLengthInSeconds() const;
    void saveSession();
    void loadLastSession();

private:
	juce::AudioFormatManager formatManager;
	std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
	juce::AudioTransportSource transportSource;
	juce::File audioFolder;
	double playbackSpeed = 1.0;
	double origunalSampleRate = 44100.0;
	juce::File lastSessionFile = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
	.getChildFile("session.txt");
	juce::File lastAudioFile;
	bool isFadingIn = false;
	bool isFadingOut = false;
	float fadeGain = 0.0f;
	void timerCallback() override;


	// JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)

};