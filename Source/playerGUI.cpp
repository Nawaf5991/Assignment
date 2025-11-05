#include "playerGUI.h"  //PlayerGUI.cpp
#include<taglib/fileref.h>
#include<taglib/tag.h>
void ::PlayerGUI::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    playerAudio.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void ::PlayerGUI::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    playerAudio.getNextAudioBlock(bufferToFill);
}
void ::PlayerGUI::releaseResources()
{
    playerAudio.releaseResources();
}
void PlayerGUI::paint(juce::Graphics& g)
{ 
    g.fillAll(juce::Colours::darkgrey); 
        g.fillAll(juce::Colour(40, 40, 45));
        g.setColour(juce::Colour(60, 60, 70));
        g.fillRoundedRectangle(10, 10, getWidth() - 20, 200, 10.0f);
        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(18.0f, juce::Font::bold));
        g.drawText("Simple Audio Player", getLocalBounds(), juce::Justification::centredTop, false);
    

}

PlayerGUI::PlayerGUI()
{
    // Add buttons
    for (auto* btn : { &loadButton, &restartButton , &stopButton, &playButton , &muteButton, &goToStarButton , &goToEndButton, &nextButton 
        , &prevButton,&setALoopButton,&setBLoopButton,& forwardButton,& backwardButton ,& addMarkerButton ,& nextMarkerButton 
        ,& prevMarkerButton })
    {
        btn->addListener(this); 
        addAndMakeVisible(btn);
      

    }

    // Volume slider
    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);

    //speed slider  
    speedSlider.setRange(0.25, 2.0, 0.25);
    speedSlider.setValue(1.0);
    speedSlider.addListener(this);
    addAndMakeVisible(speedSlider);
    playerAudio.loadLastSession();

    // Labels
    titleLabel.setText("Title: ", juce::dontSendNotification);
    artistLabel.setText("Artist: ", juce::dontSendNotification);
    albumLabel.setText("Album: ", juce::dontSendNotification);
    yearLabel.setText("Year: ", juce::dontSendNotification);

    addAndMakeVisible(titleLabel);
    addAndMakeVisible(artistLabel);
    addAndMakeVisible(albumLabel);
    addAndMakeVisible(yearLabel);

    // Position slider
    positionSlider.setRange(0.0, 1.0);
    positionSlider.addListener(this);
    addAndMakeVisible(positionSlider);

    // Time labels
    addAndMakeVisible(currentTimeLabel);
    addAndMakeVisible(totalTimeLebel);

    currentTimeLabel.setText("0:00", juce::dontSendNotification);
    totalTimeLebel.setText("0:00", juce::dontSendNotification);
    startTimer(100);
    //  player2
    addAndMakeVisible(loadButton2);
    addAndMakeVisible(playButton2);
    addAndMakeVisible(volumeSlider2);

    loadButton2.addListener(this);
    playButton2.addListener(this);

    volumeSlider2.setRange(0.0, 1.0, 0.01);
    volumeSlider2.setValue(0.5);
    volumeSlider2.addListener(this);
}
void PlayerGUI::resized()
{
    int y = 20;
    loadButton.setBounds(50, 20, 80, 40);
    restartButton.setBounds(150,20, 80, 40);
    stopButton.setBounds(250, 20, 80, 40);
    playButton.setBounds(350, 20, 80, 40);
    muteButton.setBounds(50, 70, 80, 40);
    goToStarButton.setBounds(150, 70, 80, 40);
    goToEndButton.setBounds(250, 70, 80, 40);
    nextButton.setBounds(350, 70, 80, 40);
    prevButton.setBounds(450, 70, 80, 40);
    titleLabel.setBounds(50, 120, 80, 40);
    artistLabel.setBounds(150, 120, 80, 40);
    albumLabel.setBounds(250, 120, 80, 40);
    yearLabel.setBounds(350, 120, 80, 40);
    setALoopButton.setBounds(50, 170, 80, 40);
    setBLoopButton.setBounds(150, 170, 80, 40);
    forwardButton.setBounds(250, 170, 80, 40);
    backwardButton.setBounds(350, 170, 80, 40);
    addMarkerButton.setBounds(450, 170, 100, 40);
    prevMarkerButton.setBounds(550, 170, 100, 40);
    nextMarkerButton.setBounds(650, 170, 100, 40);
    //player2
    loadButton2.setBounds(450, 20, 80, 40);
    playButton2.setBounds(550, 20, 80, 40);
    volumeSlider2.setBounds(550, 80, 180, 30);

    /*prevButton.setBounds(340, y, 80, 40);
    nextButton.setBounds(440, y, 80, 40);*/

    volumeSlider.setBounds(20, 220, getWidth() - 40, 30);
    speedSlider.setBounds(20, 300, getWidth() - 40, 30);
    positionSlider.setBounds(20, 400, getWidth() - 40, 30);
    currentTimeLabel.setBounds(20, 500, 60, 20);
    totalTimeLebel.setBounds(getWidth() - 80,500 , 60, 20);

}
PlayerGUI::~PlayerGUI()
{
    stopTimer();
     playerAudio.saveSession();
}
void PlayerGUI::buttonClicked(juce::Button* button)
{
    if (button == &loadButton)
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Select audio files...",
            juce::File{},
            "*.wav;*.mp3;*.aiff;*.flac;*.ogg;*.m4a"
        );

        fileChooser->launchAsync(
        juce::FileBrowserComponent::openMode
      | juce::FileBrowserComponent::canSelectFiles
      | juce::FileBrowserComponent::canSelectMultipleItems,
      [this](const juce::FileChooser& fc)
            {
           playlistFiles.clear();
          auto results = fc.getResults();

     for (auto& f : results)
     playlistFiles.add(f);

     if (playlistFiles.size() > 0)
     {
         currentFileIndex = 0;
         playerAudio.loadFile(playlistFiles[currentFileIndex]);
         playerAudio.play();
          
         auto file = playlistFiles[currentFileIndex];
         TagLib::FileRef f(file.getFullPathName().toRawUTF8());
         if (!f.isNull() && f.tag())
         {
             auto* tag = f.tag();

             titleLabel.setText("Title: " + juce::String(tag->title().toCString(true)), juce::dontSendNotification);
             artistLabel.setText("Artist: " + juce::String(tag->artist().toCString(true)), juce::dontSendNotification);
             albumLabel.setText("Album: " + juce::String(tag->album().toCString(true)), juce::dontSendNotification);
             yearLabel.setText("Year: " + juce::String(tag->year()), juce::dontSendNotification);

             if (f.audioProperties())
             {
                 int seconds = f.audioProperties()->length();
                 int minutes = seconds / 60;
                 seconds = seconds % 60;
                
             }
         }

     }
      });
    }
    //player 2
    if (button == &loadButton2)
    {
        fileChooser = std::make_unique<juce::FileChooser>("Select second audio file...",
         juce::File{},
          "*.wav;*.mp3;*.aiff;*.flac;*.ogg;*.m4a");
      fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
       [this](const juce::FileChooser& fc) {
        auto file = fc.getResult();
      if (file.existsAsFile()) {
      playerAudio2.loadFile(file);
      playerAudio2.play();  
      }
    });
    }



    if (button == &playButton2)
    {
        playerAudio2.play();
    }

    if (button == &restartButton)
    {
        playerAudio.setPosition(0.0);
        playerAudio.play();
    }

    if (button == &stopButton)
    {
        playerAudio.stop();
    }
    if (button == &playButton)
    {
        playerAudio.play();
        if (button == &playButton)
        {
            static bool isPlaying = false; 

            if (isPlaying)
            {
                playerAudio.stop();
                playButton.setButtonText("Play");
            }
            else
            {
                playerAudio.play();
                playButton.setButtonText("Pause");
            }

            isPlaying = !isPlaying; 
        }

    }
  if (button == &muteButton) {
    static bool isMuted = false;

    if (isMuted){
     playerAudio.setGain(1.0f);  
     muteButton.setButtonText("Mute");
 }
  else {
  playerAudio.setGain(0.0f);  
  muteButton.setButtonText("Unmute");
 }
 isMuted = !isMuted;
 }
   if (button == &goToStarButton) {
     playerAudio.setPosition(0.0);
}
   if (button == &goToEndButton) {
       double length = playerAudio.getLength();
       if (length > 0) {
           playerAudio.setPosition(length - 0.1);
       }
   }
   if (button == &nextButton)
   {
       if (playlistFiles.size() > 0)
       {
           currentFileIndex = (currentFileIndex + 1) % playlistFiles.size();
           playerAudio.loadFile(playlistFiles[currentFileIndex]);
           playerAudio.play();
       }
   }
   if (button == &prevButton)
   {
       if (playlistFiles.size() > 0)
       {
           currentFileIndex = (currentFileIndex - 1 + playlistFiles.size()) % playlistFiles.size();
           playerAudio.loadFile(playlistFiles[currentFileIndex]);
           playerAudio.play();
       }
   }
   if (button == &setALoopButton)
   {
       loopA = playerAudio.getCurrentPosition();
       if (loopB > loopA)
           loopingOn = true;
   }

   if (button == &setBLoopButton)
   {
       loopB = playerAudio.getCurrentPosition();
       if (loopB > loopA)
           loopingOn = true;
   }
   if (button == &forwardButton)
   {
       double pos = playerAudio.getCurrentPosition();
       playerAudio.setPosition(pos + 10.0);
   }

   if (button == &backwardButton)
   {
       double pos = playerAudio.getCurrentPosition();
       playerAudio.setPosition(pos - 10.0);
   }
   if (button == &addMarkerButton)
   {
       double pos = playerAudio.getPosition();
       markers.push_back(pos);
       currentMarkerIndex = markers.size() - 1;
       juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::InfoIcon,
           "Marker Added", "Added marker at position: " + juce::String(pos, 2) + " seconds.");
   }
   else if (button == &nextMarkerButton)
   {
       if (markers.empty())
           return;

       currentMarkerIndex++;
       if (currentMarkerIndex >= (int)markers.size())
           currentMarkerIndex = 0; 

       playerAudio.setPosition(markers[currentMarkerIndex]);
   }
   else if (button == &prevMarkerButton)
   {
       if (markers.empty())
           return;

       currentMarkerIndex--;
       if (currentMarkerIndex < 0)
           currentMarkerIndex = (int)markers.size() - 1; 

       playerAudio.setPosition(markers[currentMarkerIndex]);
   }
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        playerAudio.setGain((float)slider->getValue());
    }
    else if (slider == &speedSlider)
    {  
        double newSpeed = slider->getValue();
        playerAudio.setSpeed(newSpeed);
    }
    else if (slider == &positionSlider)
    {
        double len = playerAudio.getLength();
        if (len > 0.0)
            playerAudio.setPosition(slider->getValue() * len);
    }
    else if (slider == &volumeSlider2)
        playerAudio2.setGain((float)slider->getValue());

}

void PlayerGUI::timerCallback()
{
    double len = playerAudio.getLength();
    if (len > 0.0)
    {
        double cur = playerAudio.getCurrentPosition();
        double pos = cur / len;

      
        positionSlider.setValue(pos, juce::dontSendNotification);

        int c = (int)cur;
        int t = (int)len;

        currentTimeLabel.setText(
            juce::String(c / 60) + ":" + juce::String(c % 60).paddedLeft('0', 2),
            juce::dontSendNotification);

        totalTimeLebel.setText(
            juce::String(t / 60) + ":" + juce::String(t % 60).paddedLeft('0', 2),
            juce::dontSendNotification);
    }
    if (loopingOn)
    {
        double pos = playerAudio.getCurrentPosition();
        if (pos >= loopB && loopB > loopA)
        {
            playerAudio.setPosition(loopA);
        }
    }

}



