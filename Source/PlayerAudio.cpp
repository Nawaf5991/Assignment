#include "PlayerAudio.h"                           //PlayerAudio.cpp
#include "playerGUI.h"
#include<juce_audio_formats/juce_audio_formats.h>
PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
}

PlayerAudio::~PlayerAudio()
{
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate){
    
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    origunalSampleRate = sampleRate > 0 ? sampleRate : 44100.0;

}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill){
    if (readerSource == nullptr) return;
    transportSource.getNextAudioBlock(bufferToFill);
    checkForLoop();
}
void PlayerAudio::releaseResources(){
    transportSource.releaseResources();
}
bool PlayerAudio::loadFile(const juce::File& file)
{
    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
        {
            origunalSampleRate = reader->sampleRate;

            // ?? Disconnect old source first
            transportSource.stop();
            transportSource.setSource(nullptr);
            readerSource.reset();

            // Create new reader source
            readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);

            // Attach safely
            transportSource.setSource(readerSource.get(),
                0,
                nullptr,
                reader->sampleRate);
           // transportSource.start();
            lastAudioFile = file;
            saveSession();
            audioFolder = file.getParentDirectory();
           

        }
        return true;
    }
    

}

void PlayerAudio::play()
{
    if (!readerSource)
        return;

    transportSource.setGain(0.0f);
    fadeGain = 0.0f;
    isFadingIn = true;
    isFadingOut = false;
    transportSource.start();
    startTimer(50);
}
void PlayerAudio::stop()
{
    if (!readerSource)
        return;

    isFadingOut = true;
    isFadingIn = false;
    startTimer(50);
}

void PlayerAudio::setGain(float gain)
{
    transportSource.setGain(gain);
}
void PlayerAudio::setPosition(double pos)
{
    transportSource.setPosition(pos);

}
double PlayerAudio::getPosition() const
{
    return transportSource.getCurrentPosition();
}

double PlayerAudio::getLength() const
{
    return transportSource.getLengthInSeconds();
}
void PlayerAudio::checkForLoop()
{
  if (readerSource.get() != nullptr)
 {
        
   if (transportSource.getCurrentPosition() >= transportSource.getLengthInSeconds() - 0.05)
    {       
     juce::Array<juce::File> files;
     audioFolder.findChildFiles(files, juce::File::findFiles, false, "*.wav;*.mp3;*.aiff;*.flac");

   if (files.size() > 0)
     {
   juce::File nextFile = files.getReference(juce::Random::getSystemRandom().nextInt(files.size()));         
  loadFile(nextFile);
   play();
    }
     }
    }
}

void PlayerAudio::setSpeed(double ratio)
{
        if (ratio <= 0.0)
            ratio = 0.1;
        playbackSpeed = ratio;
        const double currentPos = transportSource.getCurrentPosition();
        transportSource.stop();
        transportSource.setSource(readerSource.get(), 0, nullptr, origunalSampleRate * playbackSpeed);
        transportSource.setPosition(currentPos);
        transportSource.start();
}
double PlayerAudio::getCurrentPosition() const
{
    return transportSource.getCurrentPosition();
}

double PlayerAudio::getLengthInSeconds() const
{
    return transportSource.getLengthInSeconds(); 
}
void PlayerAudio::saveSession()
{
    if (!readerSource)
        return;

    double pos = transportSource.getCurrentPosition();

    juce::String sessionText;
    sessionText << lastAudioFile.getFullPathName() << "\n";
    sessionText << juce::String(pos) << "\n";

    lastSessionFile.replaceWithText(sessionText);
}
void PlayerAudio::loadLastSession()
{
    if (!lastSessionFile.existsAsFile())
        return;

    juce::StringArray lines;
    lines.addLines(lastSessionFile.loadFileAsString());

    if (lines.size() >= 2)
    {
        juce::File file(lines[0]);
        double pos = lines[1].getDoubleValue();

        if (file.existsAsFile())
        {
            loadFile(file);
            transportSource.setPosition(pos);
            lastAudioFile = file;
        }
    }
}
void PlayerAudio::timerCallback()
{
    if (isFadingIn)
    {
        fadeGain += 0.05f;
        if (fadeGain >= 1.0f)
        {
            fadeGain = 1.0f;
            isFadingIn = false;
            stopTimer();
        }
        transportSource.setGain(fadeGain);
    }
    else if (isFadingOut)
    {
        fadeGain -= 0.05f;
        if (fadeGain <= 0.0f)
        {
            fadeGain = 0.0f;
            isFadingOut = false;
            stopTimer();
            transportSource.stop();
        }
        transportSource.setGain(fadeGain);
    }
}

