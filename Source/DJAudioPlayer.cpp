/*
  ==============================================================================

    DJAudioPlayer.cpp
    Created: 28 Feb 2026 11:12:10am
    Author:  Lakshaya Rajakumaran

  ==============================================================================
*/
#include "DJAudioPlayer.h"
#include <iostream>

//==============================================================================

DJAudioPlayer::DJAudioPlayer(juce::AudioFormatManager& _formatManager)
    : formatManager(_formatManager)
{
}

DJAudioPlayer::~DJAudioPlayer()
{
    releaseResources();
}

//==============================================================================

void DJAudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);

    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlockExpected;
    spec.numChannels = 2;

    lowFilter.prepare(spec);
    midFilter.prepare(spec);
    highFilter.prepare(spec);

    setLowEQ(0.0f);
    setMidEQ(0.0f);
    setHighEQ(0.0f);
    hotCues.resize(8, -1);
    
    
    updateEQ();
}

void DJAudioPlayer::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    // Fill audio from transport/resampler
    resampleSource.getNextAudioBlock(bufferToFill);

    // Wrap audio for JUCE DSP (single declaration)
    juce::dsp::AudioBlock<float> block(*bufferToFill.buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);

    // Process EQ filters
    lowFilter.process(context);
    midFilter.process(context);
    highFilter.process(context);

    // Update EQ safely in audio thread
    updateEQ();
}

void DJAudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

//==============================================================================

void DJAudioPlayer::loadURL(juce::URL audioURL)
{
    transportSource.stop();
    transportSource.setSource(nullptr);

    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));

    if (reader != nullptr)
    {
        std::unique_ptr<juce::AudioFormatReaderSource> newSource(
            new juce::AudioFormatReaderSource(reader, true));

        transportSource.setSource(newSource.get(),
                                  0,
                                  nullptr,
                                  reader->sampleRate);

        readerSource.reset(newSource.release());

        transportSource.setPosition(0.0);
    }
}
//==============================================================================

void DJAudioPlayer::start() { transportSource.start(); }
void DJAudioPlayer::stop() { transportSource.stop(); }

void DJAudioPlayer::setGain(double gain)
{
    if (gain < 0.0 || gain > 1.0)
        std::cout << "Gain must be between 0 and 1\n";
    else
        transportSource.setGain(gain);
}

void DJAudioPlayer::setSpeed(double ratio)
{
    if (ratio <= 0.0 || ratio > 100.0)
        std::cout << "Speed ratio invalid\n";
    else
        resampleSource.setResamplingRatio(ratio);
}

void DJAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

void DJAudioPlayer::setPositionRelative(double pos)
{
    if (transportSource.getLengthInSeconds() > 0)
        transportSource.setPosition(pos * transportSource.getLengthInSeconds());
}

double DJAudioPlayer::getPositionRelative() const
{
    if (transportSource.getLengthInSeconds() > 0.0)
        return transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();
    return 0.0;
}

//==============================================================================
// Hot cues

void DJAudioPlayer::setHotCue(int index)
{
    if (index >= 0 && index < 8)
        hotCues[index] = getPositionRelative();
}

void DJAudioPlayer::jumpToHotCue(int index)
{
    if (index >= 0 && index < 8 && hotCues[index] >= 0.0)
        setPositionRelative(hotCues[index]);
}

void DJAudioPlayer::clearHotCues()
{
    for (auto& c : hotCues)
        c = -1.0;
}

std::vector<double> DJAudioPlayer::getHotCues() const
{
    return hotCues;
}

void DJAudioPlayer::setHotCues(const std::vector<double>& cues)
{
    hotCues = cues;
}

//==============================================================================
// EQ
//==============================================================================
// EQ (Clean Version)

void DJAudioPlayer::setLowEQ(float gain)
{
    lowEQ.store(gain);
}

void DJAudioPlayer::setMidEQ(float gain)
{
    midEQ.store(gain);
}

void DJAudioPlayer::setHighEQ(float gain)
{
    highEQ.store(gain);
}

//==============================================================================

void DJAudioPlayer::updateEQ()
{
    using Coeff = juce::dsp::IIR::Coefficients<float>;

    *lowFilter.state = *Coeff::makeLowShelf(
        currentSampleRate,
        200.0f,
        0.707f,
        juce::Decibels::decibelsToGain(lowEQ.load())
    );

    *midFilter.state = *Coeff::makePeakFilter(
        currentSampleRate,
        1000.0f,
        0.707f,
        juce::Decibels::decibelsToGain(midEQ.load())
    );

    *highFilter.state = *Coeff::makeHighShelf(
        currentSampleRate,
        5000.0f,
        0.707f,
        juce::Decibels::decibelsToGain(highEQ.load())
    );
}
