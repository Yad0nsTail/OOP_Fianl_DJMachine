#pragma once

#include <JuceHeader.h>

class AudioPlayer : public juce::AudioSource
{
public:
    AudioPlayer(std::string name);
    ~AudioPlayer() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void releaseResources() override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;

    bool loadFile(const juce::File& file);
    void setGain(float gain);
    void setSpeed(float speed);
    void start();
    void stop();

    void resetPosition() {
        transportSource.setPosition (0.0);
    }

    bool isPlaying() {
        return transportSource.isPlaying();
    }

    double getCurrentTime() {
        return transportSource.getCurrentPosition();
    }

    double getCurrentPosition() const;
    double getTrackLength() const;
    double getLengthInSeconds() const {
        return transportSource.getLengthInSeconds();
    }

    void setPosition(double time) {
        transportSource.setPosition(time);
    }

private:
    std::string name;
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    juce::ResamplingAudioSource resamplingSource;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioPlayer)
};