#pragma once

#include <JuceHeader.h>
#include "DjAudioPlayer.h"
#include "WaveformDisplay.h"

class DeckGUI  : public juce::Component,
                 public Button::Listener,
                 public Slider::Listener,
                 public FileDragAndDropTarget,
                 public MultiTimer
{
public:
    DeckGUI(DjAudioPlayer* player,
            AudioFormatManager &formatManagerToUse,
            AudioThumbnailCache &cacheToUse);
    ~DeckGUI() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    
    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider *slider) override;
    
    bool isInterestedInFileDrag(const StringArray &files) override;
    void filesDropped(const StringArray &files, int x, int y) override;
    
    
    void timerCallback(int timerID) override;
    
    void loadFileToDeck(URL audioURL);
private:
    
    TextButton playButton{"Play"};
    TextButton stopButton{"Stop"};
    TextButton loadButton{"Load To Deck"};
    TextButton fadeInButton{"Fade in"};
    TextButton fadeOutButton{"Fade out"};
    
    bool isFadingIn;
    bool isFadingOut;
    
    
    Slider volSlider;
    Slider speedSlider;
    Slider posSlider;
    
    DjAudioPlayer* player;
    
    WaveformDisplay waveformDisplay;
    
    juce::FileChooser fChooser{"Select a file..."};
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DeckGUI)
};
