#pragma once

#include <JuceHeader.h>
#include "AudioPlayer.h"

class CustomDeckControlComponent : public juce::AudioAppComponent,
                                   public juce::Button::Listener,
                                   public juce::Slider::Listener,
                                   public juce::Timer
{
public:
    CustomDeckControlComponent();
    ~CustomDeckControlComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

    void loadTrack(const juce::File& file);
    double getCurrentPosition() const;
    double getTrackLength() const;

    void releaseResources() override {
        transportSource->releaseResources();
    }

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override {
        audioPlayer.prepareToPlay(samplesPerBlockExpected, sampleRate);
    }

    void getNextAudioBlock(const juce::AudioSourceChannelInfo &bufferToFill) override {
        audioPlayer.getNextAudioBlock(bufferToFill);
    }

    void timerCallback() override {
        if (trackProgressBar.getThumbBeingDragged() < 0) {
            trackProgressBar.setValue(audioPlayer.getCurrentTime(), juce::dontSendNotification);
        }
        startTimer(10);
    }

    void sliderDragEnded() {
        audioPlayer.setPosition(trackProgressBar.getValue());
    }

    AudioPlayer& getAudioPlayer();

private:
    juce::TextButton playButton;
    juce::TextButton pauseButton;
    juce::TextButton stopButton;
    juce::Slider volumeSlider;
    juce::Slider speedSlider;
    juce::Slider trackProgressBar;

    juce::Label volumeLabel;
    juce::Label speedLabel;

    AudioPlayer audioPlayer{"customdeckaudioplayer"};

    std::unique_ptr<juce::AudioFormatManager> formatManager;
    std::unique_ptr<juce::AudioTransportSource> transportSource;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CustomDeckControlComponent)
};
