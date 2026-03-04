#include <JuceHeader.h>
#include "PlaylistComponent.h"

#include <iostream>
#include <fstream>

PlaylistComponent::PlaylistComponent(DeckGUI* _deckGUI1,
                                     DeckGUI* _deckGUI2)
                                    : deck1(_deckGUI1),
                                      deck2(_deckGUI2)
{
    tableComponent.setModel(this);
    tableComponent.getHeader().addColumn(" ", 1, 20);
    tableComponent.getHeader().addColumn("Title", 2, 100);
    tableComponent.getHeader().addColumn("Length", 3, 50);
    tableComponent.getHeader().addColumn(" ", 4, 20);
    tableComponent.getHeader().setStretchToFitActive(true);
    tableComponent.setColour(ListBox::backgroundColourId, juce::Colour(36, 50, 94));
    
    
    addAndMakeVisible(tableComponent);
    
    addAndMakeVisible(loadFilesButton);
    loadFilesButton.addListener(this);
    
    // search text
    addAndMakeVisible(searchTrackText);
    searchTrackText.addListener(this);
    searchTrackText.setJustification(juce::Justification::Flags::centredLeft);
    
    searchTrackText.setMultiLine(false); // juce reference - track search only needs one line of text so multiline false
    searchTrackText.addListener(this);
    
    // for audio length
    formatManager.registerBasicFormats();
    
    // load state from last session
    // idea of getting special location
    // from juce forum https://forum.juce.com/t/appropriate-file-path/29817 accessed 8/23/2022,  author alibarker1, Oct 2018,
    File path = File::getSpecialLocation (File::currentApplicationFile).getSiblingFile("library.txt");
    std::ifstream file(path.getFullPathName().toStdString());
    if (file.is_open())
    {
        // https://www.systutorials.com/how-to-process-a-file-line-by-line-in-c/ accessed 08/22/2022, POSTED ON MAR 24, 2018 , author unknown
        std::string line;
        int countToThree = 0; // each row goes as name, URL, length: this solution is instead of CSV way of storing data
        while (std::getline(file, line)) {
            switch(countToThree)
            {
                case 0:
                    trackTitles.push_back(juce::String{line});
                    ++countToThree;
                    break;
                case 1:
                    trackURLs.push_back(juce::URL{line});
                    ++countToThree;
                    break;
                case 2:
                    tracksLengthInSec.push_back(line);
                    countToThree = 0;
                    break;
            }
        }
        updateTableContent();
    }
    else {
        std::cout << "PlaylistComponent::PlaylistComponent could not load a file" << std::endl;
    }
}

PlaylistComponent::~PlaylistComponent()
{
    // save current state
    File path = File::getSpecialLocation (File::currentApplicationFile).getSiblingFile("library.txt");
    std::ofstream file(path.getFullPathName().toStdString());
    if (file.is_open())
    {
        for (int i = 0; i < trackTitles.size(); i++)
        {
            file << trackTitles[i].toStdString() << std::endl;
            file << trackURLs[i].toString(0) << std::endl;
            file << tracksLengthInSec[i] << std::endl;
        }
    }
    else {
        std::cout << "PlaylistComponent::PlaylistComponent could not save to file" << std::endl;
    }
}

void PlaylistComponent::paint (juce::Graphics& g)
{
    g.fillAll(juce::Colour(36, 50, 94));
    
    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component
    
    g.setColour (juce::Colours::white);
    g.setFont (14.0f);
    
    g.drawSingleLineText("<- Search Track", getWidth()/2, getHeight()*0.75/20);
}

void PlaylistComponent::resized()
{
    double rowHeight = getHeight() / 20;
    searchTrackText.setBounds(0, 0, getWidth()/2, rowHeight);
    tableComponent.setBounds(0, rowHeight, getWidth(), 17*rowHeight);
    
    loadFilesButton.setBounds(getWidth()/7, 18.25* rowHeight, getWidth()* 5/7, rowHeight*1.5);
    loadFilesButton.setColour(TextButton::buttonColourId,juce::Colour(57, 80, 153));
}

int PlaylistComponent::getNumRows() {
    return searchedTrackTitles.size();
}

void PlaylistComponent::paintRowBackground (juce::Graphics & g, int rowNumber, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
    {
        g.fillAll(juce::Colour(57, 80, 153));
    }
    else {
        g.fillAll(juce::Colour(36, 50, 94));
    }
    
}

void PlaylistComponent::paintCell (Graphics& g,
                                   int rowNumber,
                                   int columnId,
                                   int width, int height,
                                   bool rowIsSelected)
{
    // visual aspects
    g.setColour(juce::Colours::white);
    
    // track titles
    if (columnId == 2)
    {
        g.drawText(searchedTrackTitles[rowNumber], 1, 0, width - 4, height, Justification::centredLeft, true);
    }
    
    // length of tracks
    if (columnId == 3)
    {
        // trackLengthsInSec is double, for .drawText needs string
        g.drawText(searchedTracksLengthInSec[rowNumber],1, 0, width - 4, height, Justification::horizontallyCentred, true);
    }
}

Component* PlaylistComponent::refreshComponentForCell(int rowNumber,
                                                      int columnId,
                                                      bool isRowSelected,
                                                      Component *existingComponentToUpdate)
{
    if (columnId == 1)
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{"<-"};
            String id{std::to_string(rowNumber)+" playOnDeck1"};
            btn->setComponentID(id);
            
            btn->addListener(this);
            existingComponentToUpdate = btn;
        }
    }
    
    if (columnId == 4)
    {
        if (existingComponentToUpdate == nullptr)
        {
            TextButton* btn = new TextButton{"->"};
            String id{std::to_string(rowNumber)+" playOnDeck2"};
            btn->setComponentID(id);
            
            btn->addListener(this);
            existingComponentToUpdate = btn;
        }
    }
    
    return existingComponentToUpdate;
}

void PlaylistComponent::textEditorTextChanged(TextEditor &searchTrackText)
{
    updateTableContent();
}

void PlaylistComponent::buttonClicked(Button* button)
{
    if (button == &loadFilesButton)
    {
        if(fChooser.browseForMultipleFilesToOpen())
        {
            Array<juce::File> chosenFiles = fChooser.getResults();
            for (auto file : chosenFiles) // itarate over the array of chosen files
            {
                // add file names to trackTitles as track names without the file type
                trackTitles.push_back((file.getFileNameWithoutExtension()).toStdString());
                
                // add file url to trackURLs vector, so that can be passed to DeckGUI when loading track
                trackURLs.push_back(URL{file});
                
                // get song length
                std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
                auto* reader = formatManager.createReaderFor(file);
                juce::AudioTransportSource transportSource;
                if (reader != nullptr)
                {
                    auto newSource = std::make_unique<juce::AudioFormatReaderSource> (reader, true);
                    transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
                    int trackLengthInSec = trunc(transportSource.getLengthInSeconds());
                    int min = trackLengthInSec/60;
                    int sec = (int)trackLengthInSec % 60;
                    std::string trackLengthInMinAndSec = std::to_string(min) +
                    "m " +
                    std::to_string(sec) +
                    "s";
                    tracksLengthInSec.push_back(trackLengthInMinAndSec);
                    readerSource.reset (newSource.release());
                }
            }
            updateTableContent();
        }
    }
    else
    {
        // change string to char to array to have pointer to split it
        // https://www.digitalocean.com/community/tutorials/convert-string-to-char-array-c-plus-plus - author: Safa Mulani, website accessed on 14/8/2022
        std::string buttonIdString = button->getComponentID().toStdString();
        char buttonIdCharArray[buttonIdString.length() + 1];
        strcpy(buttonIdCharArray, buttonIdString.c_str());
        
        // how to split string so I know if its play button on left or right
        // https://www.javatpoint.com/how-to-split-strings-in-cpp - author: unknown, website accessed on 14/8/2022
        char* ptr;
        ptr = std::strtok(buttonIdCharArray," "); // split by white space
        int rowNumber = std::stoi(ptr); // row number of which load record was clicked
        ptr = std::strtok(NULL, " ");
        std::string columnID = ptr;
        
        if (columnID == "playOnDeck1")
            deck1->loadFileToDeck(trackURLs[rowNumber]);
        
        if (columnID == "playOnDeck2")
            deck2->loadFileToDeck(trackURLs[rowNumber]);
    }
}

void PlaylistComponent::updateTableContent()
{
    // updates table content with checking for matichng word in text
    // if searchedTrack is empty text just present the whole array of loaded tracks to playlist
    
    juce::String searchedTrackName = searchTrackText.getText();
    if (searchedTrackName.isEmpty()){
        searchedTrackTitles = trackTitles;
        searchedTrackURLs = trackURLs;
        searchedTracksLengthInSec = tracksLengthInSec;
    }
    else {
        searchedTrackTitles.clear();
        searchedTrackURLs.clear();
        searchedTracksLengthInSec.clear();
        for (int i = 0; i < trackTitles.size(); i++)
        {
            if (trackTitles[i].containsIgnoreCase(searchedTrackName))
            {
                searchedTrackTitles.push_back(trackTitles[i]);
                searchedTrackURLs.push_back(trackURLs[i]);
                searchedTracksLengthInSec.push_back(tracksLengthInSec[i]);
            }
        }
    }
    tableComponent.updateContent();
}

