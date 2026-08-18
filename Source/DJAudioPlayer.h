#pragma once

#include <vector>
#include <atomic>
#include "../JuceLibraryCode/JuceHeader.h"
#include <juce_dsp/juce_dsp.h>

class DJAudioPlayer : public juce::AudioSource
{
public:
    DJAudioPlayer(juce::AudioFormatManager& _formatManager);
    ~DJAudioPlayer() override;

    //==================================================
    // AudioSource overrides
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    //==================================================
    // Track control
    void loadURL(juce::URL audioURL);
    void start();
    void stop();

    void setGain(double gain);
    void setSpeed(double ratio);
    void setPosition(double posInSecs);
    void setPositionRelative(double pos);

    double getPositionRelative() const;

    //==================================================
    // HOT CUES (R3)
    void setHotCue(int index);
    void jumpToHotCue(int index);
    void clearHotCues();

    std::vector<double> getHotCues() const;
    void setHotCues(const std::vector<double>& cues);

    //==================================================
    // EQ (R4)
    void setLowEQ(float value);
    void setMidEQ(float value);
    void setHighEQ(float value);

    float getLowEQ() const { return lowEQ.load(); }
    float getMidEQ() const { return midEQ.load(); }
    float getHighEQ() const { return highEQ.load(); }

private:
    //==================================================
    // Audio engine
    juce::AudioFormatManager& formatManager;

    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    juce::ResamplingAudioSource resampleSource { &transportSource, false, 2 };

    //==================================================
    // DSP Filters (3-Band EQ)
    using Filter = juce::dsp::IIR::Filter<float>;
    using Coeff  = juce::dsp::IIR::Coefficients<float>;

    juce::dsp::ProcessorDuplicator<Filter, Coeff> lowFilter;
    juce::dsp::ProcessorDuplicator<Filter, Coeff> midFilter;
    juce::dsp::ProcessorDuplicator<Filter, Coeff> highFilter;

    //==================================================
    // Hot Cues
    std::vector<double> hotCues { 8, -1.0 };

    //==================================================
    // EQ values (atomic for real-time safety)
    std::atomic<float> lowEQ  { 0.0f };
    std::atomic<float> midEQ  { 0.0f };
    std::atomic<float> highEQ { 0.0f };

    double currentSampleRate = 44100.0;

    // Updates filter coefficients (called safely inside audio thread)
    void updateEQ();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DJAudioPlayer)
};
