#pragma once

#include <JuceHeader.h>
#include <vector>
#include <string>
#include "DeckGUI.h"

class PlaylistComponent :   public juce::Component,
public juce::TableListBoxModel,
public Button::Listener,
public TextEditor::Listener

{
public:
    PlaylistComponent(DeckGUI* deckGUI1, DeckGUI* deckGUI2);
    ~PlaylistComponent() override;
    
    void paint (juce::Graphics&) override;
    void resized() override;
    
    // table functions
    int getNumRows() override;
    void paintRowBackground (juce::Graphics &, int rowNumber, int width, int height, bool rowIsSelected)override ;
    void paintCell (Graphics&,
                    int rowNumber,
                    int columnId,
                    int width, int height,
                    bool rowIsSelected) override;
    Component* refreshComponentForCell(int rowNumebr,
                                       int columnId,
                                       bool isRowSelected,
                                       Component *existingComponentToUpdate) override;
    void buttonClicked(Button* button) override;
    
private:
    TableListBox tableComponent;
    void textEditorTextChanged(TextEditor &searchTrack) override; // public ?
    
    // storing all loaded files
    TextButton loadFilesButton{"Load To Playlist"};
    std::vector<juce::String> trackTitles;
    std::vector<juce::URL> trackURLs;
    
    // for tracks length
    juce::AudioFormatManager formatManager;
    std::vector<std::string> tracksLengthInSec; // storing
    
    // data showed based on search into the table
    TextEditor searchTrackText{"Search Track"};
    std::vector<juce::String> searchedTrackTitles;
    std::vector<juce::URL> searchedTrackURLs;
    std::vector<std::string> searchedTracksLengthInSec;
    
    /** updates table component based on taking all the loaded tracks, filtering based from searchTrackText, and loads filtered vector to table*/
    void updateTableContent();
    
    DeckGUI* deck1;
    DeckGUI* deck2;
    
    juce::FileChooser fChooser{"Select a file..."};
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PlaylistComponent)
};
