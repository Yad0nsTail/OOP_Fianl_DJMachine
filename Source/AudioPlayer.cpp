#include "AudioPlayer.h"
#include <string>

AudioPlayer::AudioPlayer(std::string _name)
    : resamplingSource(&transportSource, false, 2)
{
    name = _name;
    formatManager.registerBasicFormats();
}

AudioPlayer::~AudioPlayer() {}

void AudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resamplingSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void AudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resamplingSource.releaseResources();
}

void AudioPlayer::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    resamplingSource.getNextAudioBlock(bufferToFill);
}

bool AudioPlayer::loadFile(const juce::File& file)
{
    auto* reader = formatManager.createReaderFor(file);
    if (reader != nullptr)
    {
        std::unique_ptr<juce::AudioFormatReaderSource> newSource(new juce::AudioFormatReaderSource(reader, true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());
        return true;

    } else {
        return false;
    }
}

void AudioPlayer::setGain(float gain)
{
    transportSource.setGain(gain);
}

void AudioPlayer::setSpeed(float speed)
{
    resamplingSource.setResamplingRatio(speed);
}

void AudioPlayer::start()
{
    transportSource.start();
}

void AudioPlayer::stop()
{
    transportSource.stop();
}

double AudioPlayer::getCurrentPosition() const
{
    return transportSource.getCurrentPosition();
}

double AudioPlayer::getTrackLength() const
{
    if (readerSource != nullptr)
    {
        return readerSource->getTotalLength() / readerSource->getAudioFormatReader()->sampleRate;
    }
    return 0.0;
}
