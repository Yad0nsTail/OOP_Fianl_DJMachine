#pragma once

#include <JuceHeader.h>

class MusicLibraryComponent : public juce::Component,
                              public juce::Button::Listener,
                              public juce::TextEditor::Listener,
                              public juce::ListBoxModel
{
public:
    MusicLibraryComponent();
    ~MusicLibraryComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button* button) override;
    void textEditorTextChanged(juce::TextEditor& editor) override;

    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;

    juce::File getSelectedFile() const;
    std::function<void()> onTrackSelected;   
    std::function<void()> onDeck1ButtonClicked;
    std::function<void()> onDeck2ButtonClicked; 

private:
    juce::TextButton loadButton;
    juce::TextButton deck1Button;
    juce::TextButton deck2Button;
    juce::TextEditor searchBox;
    juce::ListBox musicList;

    void loadMusicLibrary();
    void saveMusicLibrary();
    void addMusicToLibrary(const juce::File& file);
    void filterLibraryFiles(const juce::String& searchText);


    juce::Array<juce::File> libraryFiles;
    juce::Array<juce::File> filteredFiles;
    juce::File libraryFile;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MusicLibraryComponent)
};