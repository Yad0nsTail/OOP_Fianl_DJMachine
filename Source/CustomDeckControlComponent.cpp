#include "CustomDeckControlComponent.h"

CustomDeckControlComponent::CustomDeckControlComponent()
{
    addAndMakeVisible(playButton);
    playButton.setButtonText("Play");
    playButton.addListener(this);
    playButton.setEnabled(false);

    addAndMakeVisible(pauseButton); 
    pauseButton.setButtonText("Pause");
    pauseButton.addListener(this);
    pauseButton.setEnabled(false);

    addAndMakeVisible(stopButton);
    stopButton.setButtonText("Stop");
    stopButton.addListener(this);
    stopButton.setEnabled(false);

    addAndMakeVisible(volumeSlider);
    volumeSlider.setRange(0, 100);
    volumeSlider.setNumDecimalPlacesToDisplay(0);
    volumeSlider.addListener(this);
    volumeSlider.setValue(100);

    addAndMakeVisible(speedSlider);
    speedSlider.setRange(1, 2.0);
    speedSlider.setNumDecimalPlacesToDisplay(1);
    speedSlider.addListener(this);

    addAndMakeVisible(trackProgressBar); 
    trackProgressBar.setRange(0.0, 1.0);
    trackProgressBar.setNumDecimalPlacesToDisplay(2);
    trackProgressBar.setEnabled(false);
    trackProgressBar.onDragEnd = [this] { sliderDragEnded(); };

    addAndMakeVisible(volumeLabel);
    volumeLabel.setText("Volume", juce::dontSendNotification);
    volumeLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    volumeLabel.attachToComponent(&volumeSlider, true);

    addAndMakeVisible(speedLabel);
    speedLabel.setText("Speed", juce::dontSendNotification);
    volumeLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    speedLabel.attachToComponent(&speedSlider, true);

    formatManager = std::make_unique<juce::AudioFormatManager>();
    formatManager->registerBasicFormats();

    transportSource = std::make_unique<juce::AudioTransportSource>();
    setAudioChannels (2, 2);
    startTimer(10);
}

CustomDeckControlComponent::~CustomDeckControlComponent() {
    shutdownAudio();
}

void CustomDeckControlComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
}

void CustomDeckControlComponent::resized()
{
    playButton.setBounds(10, 10, 100, 30);
    pauseButton.setBounds(120, 10, 100, 30); 
    stopButton.setBounds(230, 10, 100, 30);
    trackProgressBar.setBounds(10, 50, getWidth() - 20, 20);
    volumeSlider.setBounds(10, 80, getWidth() - 20, 30);
    speedSlider.setBounds(10, 120, getWidth() - 20, 30);
}

void CustomDeckControlComponent::buttonClicked(juce::Button* button)
{
    if (button == &playButton)
    {
        audioPlayer.start();
        if (audioPlayer.isPlaying()) {
            playButton.setEnabled(false);
            pauseButton.setEnabled(true);
            stopButton.setEnabled(true);
        }
    }
    else if (button == &pauseButton)
    {
        audioPlayer.stop();
        playButton.setEnabled(true);
        pauseButton.setEnabled(false);
       
    }
    else if (button == &stopButton)
    {
        audioPlayer.stop();
        playButton.setEnabled(true);
        pauseButton.setEnabled(false);
        stopButton.setEnabled(false);
        audioPlayer.resetPosition();
    }
}

void CustomDeckControlComponent::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        audioPlayer.setGain(volumeSlider.getValue() / 100.0);
    }
    else if (slider == &speedSlider)
    {
        audioPlayer.setSpeed(speedSlider.getValue());
    } else if (slider == &trackProgressBar) {
        audioPlayer.setPosition(trackProgressBar.getValue());
    }
}

void CustomDeckControlComponent::loadTrack(const juce::File& file)
{
    if (audioPlayer.loadFile(file)) {
        playButton.setEnabled(true);
        trackProgressBar.setRange(0.0, audioPlayer.getLengthInSeconds());
        trackProgressBar.setEnabled(true);
    } else {
        playButton.setEnabled(false);
    }
}

double CustomDeckControlComponent::getCurrentPosition() const
{
    return audioPlayer.getCurrentPosition();
}

double CustomDeckControlComponent::getTrackLength() const
{
    return audioPlayer.getTrackLength();
}

AudioPlayer& CustomDeckControlComponent::getAudioPlayer()
{
    return audioPlayer;
}

