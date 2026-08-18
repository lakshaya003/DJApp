#pragma once

#include <functional>
#include <vector>
#include <map>

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"

// ==========================================================
// 🔵 ROUND CUE BUTTON
// ==========================================================
class RoundButton : public juce::TextButton
{
public:
    RoundButton(const juce::String& name)
        : juce::TextButton(name) {}

    void paintButton(juce::Graphics& g,
                     bool isMouseOverButton,
                     bool isButtonDown) override
    {
        auto bounds = getLocalBounds().toFloat();

        g.setColour(findColour(buttonColourId));
        g.fillEllipse(bounds);

        if (isMouseOverButton)
        {
            g.setColour(juce::Colours::white.withAlpha(0.2f));
            g.fillEllipse(bounds);
        }

        g.setColour(juce::Colours::white);
        g.drawFittedText(getButtonText(),
                         getLocalBounds(),
                         juce::Justification::centred,
                         1);
    }
};

// ==========================================================
// 🔵 DECK GUI
// ==========================================================
class DeckGUI  : public juce::Component,
                 public juce::Button::Listener,
                 public juce::Slider::Listener,
                 public juce::FileDragAndDropTarget,
                 public juce::Timer
{
public:
    DeckGUI(DJAudioPlayer* player,
            juce::AudioFormatManager& formatManagerToUse,
            juce::AudioThumbnailCache& cacheToUse);

    ~DeckGUI() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    void buttonClicked(juce::Button*) override;
    void sliderValueChanged(juce::Slider*) override;

    bool isInterestedInFileDrag(const juce::StringArray&) override;
    void filesDropped(const juce::StringArray&, int, int) override;

    void timerCallback() override;

    // Track
    void loadFile(juce::URL audioURL);

    // Hot cues
    void setHotCues(const std::vector<double>& cues);
    std::vector<double> getHotCuesFromPlayer();
    void mouseUp(const juce::MouseEvent& e) override;

    // EQ
    void setEQValues(float low, float mid, float high);
    
    //DeckState
    void sendDeckState();
    
    //Sliders
    void setGain(float g);
    void setSpeed(float s);
    void setPosition(float p);

    float getLowEQ()  const { return lowEQSlider.getValue(); }
    float getMidEQ()  const { return midEQSlider.getValue(); }
    float getHighEQ() const { return highEQSlider.getValue(); }

    // Callbacks (for persistence)
    std::function<void(juce::URL)> onTrackLoaded;
    std::function<void(const std::vector<double>&)> onCuesChanged;
    std::function<void(float, float, float)> onEQChanged;

    // State snapshot for persistence or syncing
    struct DeckState {
        double gain = 0.0;
        double speed = 1.0;
        double position = 0.0; // 0..1
        float lowEQ = 0.0f;
        float midEQ = 0.0f;
        float highEQ = 0.0f;
        std::vector<double> hotCues = std::vector<double>(8, -1.0);
    };

    // Called whenever the deck state changes (sliders, cues, position timer)
    std::function<void(const DeckState&)> onDeckStateChanged;

private:

    // BPM calculation
    double estimateBPM(juce::String file);
    void calculateBPM(juce::URL audioURL);

    // Buttons
    juce::TextButton playButton { "PLAY" };
    juce::TextButton stopButton { "STOP" };
    juce::TextButton loadButton { "LOAD" };
    juce::TextButton clearCueButton { "Clear Cues" };

    RoundButton cueButtons[8]
    {
        { "C1" }, { "C2" }, { "C3" }, { "C4" },
        { "C5" }, { "C6" }, { "C7" }, { "C8" }
    };

    // Sliders
    juce::Slider volSlider;
    juce::Slider speedSlider;
    juce::Slider posSlider;

    // EQ Sliders
    juce::Slider lowEQSlider;
    juce::Slider midEQSlider;
    juce::Slider highEQSlider;
    
    // Sliders Labels
    juce::Label volLabel;
    juce::Label speedLabel;
    juce::Label posLabel;

    // EQ Slider labels
    juce::Label lowEQLabel;
    juce::Label midEQLabel;
    juce::Label highEQLabel;

    // File chooser
    juce::FileChooser fChooser { "Select a file..." };

    // Audio
    WaveformDisplay waveformDisplay;
    DJAudioPlayer* player = nullptr;
    
    //BPM
    double bpm = 0.0;
    juce::Label bpmLabel;
    
    // PER TRACK STATE STORAGE
    

    std::map<juce::String, DeckState> trackStates;
    juce::String currentTrack;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckGUI)
};
