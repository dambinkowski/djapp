#include <JuceHeader.h>
#include "DeckGUI.h"

DeckGUI::DeckGUI(
                 DjAudioPlayer* _player,
                 AudioFormatManager &formatManagerToUse,
                 AudioThumbnailCache &cacheToUse
                 ) : player(_player),
waveformDisplay(formatManagerToUse, cacheToUse)
{
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(loadButton);
    
    addAndMakeVisible(volSlider);
    addAndMakeVisible(speedSlider);
    addAndMakeVisible(posSlider);
    
    addAndMakeVisible(waveformDisplay);
    
    playButton.addListener(this);
    stopButton.addListener(this);
    loadButton.addListener(this);
    
    volSlider.addListener(this);
    speedSlider.addListener(this);
    posSlider.addListener(this);
    
    volSlider.setRange(0.0, 1.0);
    speedSlider.setRange(0.01, 2);
    posSlider.setRange(0.0, 1.0);
    
    volSlider.setSliderStyle(Slider::SliderStyle::LinearVertical);
    
    // command used: https://forum.juce.com/t/slider-hidetextbox/12636/4 , Author: adamwilson,Mar 2017, accessed on 26 Aug 2022
    // then addapted from juce reference https://docs.juce.com/master/classSlider.html accessed on 26 Aug 2022
    volSlider.setTextBoxStyle(Slider::TextEntryBoxPosition::NoTextBox, true, 0, 0);
    speedSlider.setTextBoxStyle(Slider::TextEntryBoxPosition::NoTextBox, true, 0, 0);
    posSlider.setTextBoxStyle(Slider::TextEntryBoxPosition::TextBoxBelow, true, 0, 0);
    
    startTimer(0,500); // timer Id=0 is for waveform display
    
    volSlider.setValue(1.0);
    speedSlider.setValue(1.0);
    
    volSlider.setColour(juce::Slider::thumbColourId , juce::Colour(246, 255, 0));
    speedSlider.setColour(juce::Slider::thumbColourId , juce::Colour(246, 255, 0));
    posSlider.setColour(juce::Slider::thumbColourId , juce::Colour(246, 255, 0));
    
    addAndMakeVisible(fadeInButton);
    fadeInButton.addListener(this);
    
    
    addAndMakeVisible(fadeOutButton);
    fadeOutButton.addListener(this);
    
    
}

DeckGUI::~DeckGUI()
{
    stopTimer(0);
}

void DeckGUI::paint (juce::Graphics& g)
{
    g.fillAll(juce::Colour(36, 56, 41));
    
    g.setColour (juce::Colour(77, 225, 255));
    
    g.setFont(16.0f);
    g.drawSingleLineText("Volume", getWidth()*0.5/7, getHeight()*10.5/20);
    
    g.setFont (14.0f);
    g.drawSingleLineText("Slower", getWidth()*1/7, getHeight()*17/20);
    g.drawSingleLineText("Faster", getWidth()*5/7, getHeight()*17/20);
}

void DeckGUI::resized()
{
    double rowHeight = getHeight() / 20;
    
    posSlider.setBounds(0, 0, getWidth(), rowHeight);
    waveformDisplay.setBounds(0, rowHeight, getWidth(), 7 * rowHeight);
    
    playButton.setBounds(getWidth()/7, 8*rowHeight + rowHeight /2, getWidth()*2/7, rowHeight);
    playButton.setColour(TextButton::buttonColourId,juce::Colour(93, 201, 151));
    stopButton.setBounds(getWidth()*4/7, 8*rowHeight + rowHeight/2, getWidth()*2/7, rowHeight);
    stopButton.setColour(TextButton::buttonColourId,juce::Colour(255, 69, 181));
    
    volSlider.setBounds(getWidth()/7, 10 * rowHeight, getWidth()*2/7, rowHeight*6);
    
    fadeInButton.setBounds(getWidth()*3/7, 11* rowHeight, getWidth()*3/7, rowHeight);
    fadeInButton.setColour(TextButton::buttonColourId,juce::Colour(0, 119, 255));
    fadeOutButton.setBounds(getWidth()*3/7, 14* rowHeight, getWidth()*3/7, rowHeight);
    fadeOutButton.setColour(TextButton::buttonColourId,juce::Colour(0, 76, 163));
    
    
    speedSlider.setBounds(0, 16.5 * rowHeight, getWidth(), rowHeight*2);
    
    
    loadButton.setBounds(getWidth()/7, 18.25* rowHeight, getWidth()* 5/7, rowHeight*1.5);
    loadButton.setColour(TextButton::buttonColourId,juce::Colour(62, 97, 71));
    
}

void DeckGUI::buttonClicked(Button* button)
{
    if (button == &playButton) {
        player->start();
    }
    
    if (button == &stopButton) {
        player->stop();
    }
    
    if (button == &loadButton) {
        auto fileChooserFlags =
        FileBrowserComponent::canSelectFiles;
        fChooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
                             {
            File chosenFile = chooser.getResult();
            player->loadURL(URL{chosenFile});
            waveformDisplay.loadURL(URL{chooser.getResult()});
        });
    }
    
    if (button == &fadeInButton)
    {
        startTimer(1,100); // timer Id=1 is for fading if playback feature
        isFadingIn = true;
    }
    
    if (button == &fadeOutButton)
    {
        startTimer(2,100); // timer Id=2 is for fading out playback feature
        isFadingOut = true;
    }
    
    
}

// function for slider listener
void DeckGUI::sliderValueChanged(Slider *slider)
{
    if (slider == &volSlider)
    {
        player->setGain(slider->getValue());
    }
    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
}

bool DeckGUI::isInterestedInFileDrag(const StringArray &files)
{
    return true;
}
void DeckGUI::filesDropped(const StringArray &files, int x, int y)
{
    if (files.size() == 1)
    {
        player->loadURL(URL{File{files[0]}});
        waveformDisplay.loadURL(URL{File{files[0]}});
    }
}

void DeckGUI::timerCallback(int timerId)
{
    if (timerId == 0) // it call back is for timer ID for waveform
    {
        waveformDisplay.setPositionRelative(player->getPositionRelative());
    }
    
    if (timerId == 1) // if call back is for timer ID for fading in ( timer activates when fadeInButton is clicked )
    {
        if (isFadingIn == true && volSlider.getValue() + 0.01 < 1)
        {
            player->setGain(volSlider.getValue() + 0.01);
            volSlider.setValue(volSlider.getValue() + 0.01);
        }
        else {
            player->setGain(1.0);
            volSlider.setValue(1.0);
            isFadingIn = false;
            stopTimer(1);
        }
    }
    
    if (timerId == 2) // if call back is for timer ID for fading in ( timer activates when fadeOutButton is clicked )
    {
        if (isFadingOut == true && volSlider.getValue() - 0.01 > 0)
        {
            player->setGain(volSlider.getValue() - 0.01);
            volSlider.setValue(volSlider.getValue() - 0.01);
        }
        else {
            player->setGain(0.0);
            volSlider.setValue(0.0);
            isFadingOut = false;
            stopTimer(2);
        }
    }
}

void DeckGUI::loadFileToDeck(URL audioURL)
{
    player->loadURL(audioURL);
    waveformDisplay.loadURL(audioURL);
}
