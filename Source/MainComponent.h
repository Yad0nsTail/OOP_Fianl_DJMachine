// MainComponent.h
#pragma once

#include <JuceHeader.h>
#include "CustomDeckControlComponent.h"
#include "MusicLibraryComponent.h"
#include "AudioPlayer.h"


class MainComponent : public juce::Component,
                      public juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void loadTrackToDeck1();
    void loadTrackToDeck2();
    void timerCallback() override;

private:
    CustomDeckControlComponent deck1;
    CustomDeckControlComponent deck2;
    juce::Label deck1Label; 
    juce::Label deck2Label;

    MusicLibraryComponent musicLibrary;

    juce::Slider track1ProgressBar;
    juce::Slider track2ProgressBar;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};