#include "MusicLibraryComponent.h"

MusicLibraryComponent::MusicLibraryComponent()
    : libraryFile(juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("musicLibrary.txt"))
{
    addAndMakeVisible(loadButton);
    loadButton.setButtonText("Load");
    loadButton.addListener(this);

    addAndMakeVisible(deck1Button);
    deck1Button.setButtonText("Deck 1");
    deck1Button.addListener(this);

    addAndMakeVisible(deck2Button);
    deck2Button.setButtonText("Deck 2");
    deck2Button.addListener(this);

    addAndMakeVisible(searchBox);
    searchBox.addListener(this);

    addAndMakeVisible(musicList);
    musicList.setModel(this); 
    musicList.updateContent(); 

    loadMusicLibrary();
}

MusicLibraryComponent::~MusicLibraryComponent() {
    saveMusicLibrary();

}

void MusicLibraryComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

void MusicLibraryComponent::resized()
{
    loadButton.setBounds(10, 10, 100, 30);
    deck1Button.setBounds(120, 10, 100, 30);
    deck2Button.setBounds(230, 10, 100, 30);
    searchBox.setBounds(10, 50, getWidth() - 20, 30); // searchBox 위치 변경
    musicList.setBounds(10, 90, getWidth() - 20, getHeight() - 100); // musicList 위치 변경
}

void MusicLibraryComponent::buttonClicked(juce::Button* button)
{
    if (button == &loadButton)
    {
        juce::FileChooser chooser("Select a music file to load...",
                                  juce::File{},
                                  "*.mp3;*.wav;*.aiff");

        if (chooser.browseForFileToOpen())
        {
            juce::File file = chooser.getResult();
            addMusicToLibrary(file);
            if (onTrackSelected)
            {
                onTrackSelected();
            }
        }
    }
    else if (button == &deck1Button)
    {
        if (onDeck1ButtonClicked)
        {
            onDeck1ButtonClicked();
        }
    }
    else if (button == &deck2Button)
    {
        if (onDeck2ButtonClicked)
        {
            onDeck2ButtonClicked();
        }
    }
}

void MusicLibraryComponent::textEditorTextChanged(juce::TextEditor& editor)
{
    if (&editor == &searchBox)
    {
        filterLibraryFiles(searchBox.getText());
    }
}

int MusicLibraryComponent::getNumRows()
{
    return filteredFiles.size();
}

void MusicLibraryComponent::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
        g.fillAll(juce::Colours::lightblue);

    if (rowNumber < filteredFiles.size())
    {
        g.setColour(juce::Colours::white);
        g.drawText(filteredFiles[rowNumber].getFileName(), 0, 0, width, height, juce::Justification::centredLeft);
    }
}

void MusicLibraryComponent::loadMusicLibrary()
{
    if (libraryFile.existsAsFile())
    {
        juce::FileInputStream inputStream(libraryFile);

        if (inputStream.openedOk())
        {
            while (!inputStream.isExhausted())
            {
                juce::String filePath = inputStream.readString();
                if (filePath.isNotEmpty())
                {
                    juce::File file(filePath.trim());
                    if (file.existsAsFile())
                    {
                        libraryFiles.add(file);
                    }
                }
            }
        }
    } else {

    }

    filterLibraryFiles(searchBox.getText());
    musicList.updateContent();
}

void MusicLibraryComponent::saveMusicLibrary()
{
    juce::TemporaryFile tempFile{libraryFile};
    juce::FileOutputStream outputStream(tempFile.getFile());
    
    if (!outputStream.openedOk()) {
        DBG("FileOutputStream didn't open correctly!");
        return;
    }

    for (auto& file : libraryFiles)
    {
        outputStream.writeString(file.getFullPathName() + "\n");
    }
    
    outputStream.flush();

    bool success = tempFile.overwriteTargetFileWithTemporary();

    if (!success) {
        DBG("Failes to overwrite target file!");
    }
}

void MusicLibraryComponent::addMusicToLibrary(const juce::File& file)
{
    libraryFiles.add(file);
    filterLibraryFiles(searchBox.getText()); 
}

void MusicLibraryComponent::filterLibraryFiles(const juce::String& searchText)
{
    filteredFiles.clear();

    for (auto& file : libraryFiles)
    {
        if (file.getFileName().containsIgnoreCase(searchText))
        {
            filteredFiles.add(file);
        }
    }

    musicList.updateContent(); 
}

juce::File MusicLibraryComponent::getSelectedFile() const
{
    int selectedRow = musicList.getSelectedRow();
    if (selectedRow >= 0 && selectedRow < filteredFiles.size())
    {
        return filteredFiles[selectedRow];
    }
    return juce::File();
}
