#include "DjAudioPlayer.h"

DjAudioPlayer::DjAudioPlayer(AudioFormatManager& _formatManager) : formatManager(_formatManager) // constructor
{
}

DjAudioPlayer::~DjAudioPlayer() // destructor
{
}

void DjAudioPlayer::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void DjAudioPlayer::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    resampleSource.getNextAudioBlock(bufferToFill);
}

void DjAudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

void DjAudioPlayer::loadURL(URL audioURL)
{
    AudioFormatReader* reader = formatManager.createReaderFor (audioURL.createInputStream (false));
    if (reader != nullptr)
    {
        std::unique_ptr<AudioFormatReaderSource> newSource (new AudioFormatReaderSource (reader, true));
        transportSource.setSource (newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset (newSource.release());
    }
    else {
      std::cout << "Something went wrong loading the file " << std::endl;
    }
}

void DjAudioPlayer::setGain(double gain)
{
    if(gain < 0 || gain > 1.0)
    {
        std::cout << "DjAudioPlayer::setGain gain should be between 0 and 1" << std::endl;
    }
    else {
        transportSource.setGain(gain);
    }
}

void DjAudioPlayer::setSpeed(double ratio)
{
    if(ratio < 0 || ratio > 100.0)
    {
        std::cout << "DjAudioPlayer::setSpeed ratio should be between 1 and 100" << std::endl;
    }
    else {
        resampleSource.setResamplingRatio(ratio);
    }
}

void DjAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

void DjAudioPlayer::setPositionRelative(double pos)
{
    if(pos < 0 || pos > 1.0)
    {
        std::cout << "DjAudioPlayer::setPositionRelative pos should be between 0 and 1" << std::endl;
    }
    else {
        double posInSecs = transportSource.getLengthInSeconds() * pos;
        setPosition(posInSecs);
    }
}

void DjAudioPlayer::start()
{
    transportSource.start();
}

void DjAudioPlayer::stop()
{
    transportSource.stop();
}

double DjAudioPlayer::getPositionRelative()
{
    return transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();
}

