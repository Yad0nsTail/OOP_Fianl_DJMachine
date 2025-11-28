// MainComponent.cpp
#include "MainComponent.h"

MainComponent::MainComponent()
{
    setSize (800, 400);

    addAndMakeVisible(deck1);

    addAndMakeVisible(deck2);

    addAndMakeVisible(musicLibrary);

    musicLibrary.onDeck1ButtonClicked = [this] { loadTrackToDeck1(); };
    musicLibrary.onDeck2ButtonClicked = [this] { loadTrackToDeck2(); };

    addAndMakeVisible(deck1Label);
    deck1Label.setText("Deck 1: No Track Loaded", juce::dontSendNotification);

    addAndMakeVisible(deck2Label);
    deck2Label.setText("Deck 2: No Track Loaded", juce::dontSendNotification);
}

MainComponent::~MainComponent() {}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
}

void MainComponent::resized()
{
    auto area = getLocalBounds();
    auto leftArea = area.removeFromLeft(area.getWidth() / 2);
    auto rightArea = area;
    auto deckHeight = leftArea.getHeight() / 2;
    auto labelHeight = 30;

    deck1Label.setBounds(leftArea.removeFromTop(labelHeight));
    deck1.setBounds(leftArea.removeFromTop(deckHeight - labelHeight));

    deck2Label.setBounds(leftArea.removeFromTop(labelHeight));
    deck2.setBounds(leftArea);

    auto topRightArea = rightArea.removeFromTop(rightArea.getHeight());
    musicLibrary.setBounds(topRightArea);
}

void MainComponent::loadTrackToDeck1()
{
    juce::File selectedFile = musicLibrary.getSelectedFile();
    if (selectedFile.existsAsFile())
    {
        deck1.loadTrack(selectedFile);
        deck1Label.setText("Deck 1: " + selectedFile.getFileName(), juce::dontSendNotification); 
    }
}

void MainComponent::loadTrackToDeck2()
{
    juce::File selectedFile = musicLibrary.getSelectedFile();
    if (selectedFile.existsAsFile())
    {
        deck2.loadTrack(selectedFile);
        deck2Label.setText("Deck 2: " + selectedFile.getFileName(), juce::dontSendNotification); 
    }
}

void MainComponent::timerCallback()
{
    if (deck1.getTrackLength() > 0)
    {
        track1ProgressBar.setValue(deck1.getCurrentPosition() / deck1.getTrackLength());
    }
    if (deck2.getTrackLength() > 0)
    {
        track2ProgressBar.setValue(deck2.getCurrentPosition() / deck2.getTrackLength());
    }
}