/*
  ==============================================================================

    DeckGUI.cpp
    Created: 28 Feb 2026 11:13:55am
    Author:  Lakshaya Rajakumaran

  ==============================================================================
*/

#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"

//==============================================================================
DeckGUI::DeckGUI(DJAudioPlayer* _player,
                 juce::AudioFormatManager& formatManagerToUse,
                 juce::AudioThumbnailCache& cacheToUse)
    : player(_player),
      waveformDisplay(formatManagerToUse, cacheToUse)
{
    // Buttons
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(loadButton);
    addAndMakeVisible(clearCueButton);

    playButton.addListener(this);
    stopButton.addListener(this);
    loadButton.addListener(this);
    clearCueButton.addListener(this);

    // Sliders
    addAndMakeVisible(volSlider);
    addAndMakeVisible(speedSlider);
    addAndMakeVisible(posSlider);

    volSlider.setRange(0.0, 1.0);
    speedSlider.setRange(0.01, 2.0);
    posSlider.setRange(0.0, 1.0);

    volSlider.addListener(this);
    speedSlider.addListener(this);
    posSlider.addListener(this);
    
    // DECK SLIDER LABELS
    addAndMakeVisible(volLabel);
    volLabel.setText("VOL", juce::dontSendNotification);
    volLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(speedLabel);
    speedLabel.setText("SPEED", juce::dontSendNotification);
    speedLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(posLabel);
    posLabel.setText("POS", juce::dontSendNotification);
    posLabel.setJustificationType(juce::Justification::centred);


    // EQ LABELS
    addAndMakeVisible(lowEQLabel);
    lowEQLabel.setText("LOW", juce::dontSendNotification);
    lowEQLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(midEQLabel);
    midEQLabel.setText("MID", juce::dontSendNotification);
    midEQLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(highEQLabel);
    highEQLabel.setText("HIGH", juce::dontSendNotification);
    highEQLabel.setJustificationType(juce::Justification::centred);
    

    // EQ Sliders
    addAndMakeVisible(lowEQSlider);
    addAndMakeVisible(midEQSlider);
    addAndMakeVisible(highEQSlider);
    
    
    //BPM
    addAndMakeVisible(bpmLabel);
    bpmLabel.setText("BPM: --", juce::dontSendNotification);
    bpmLabel.setJustificationType(juce::Justification::centred);
    

    
    //EQ Slider style
    for (auto* slider : { &lowEQSlider, &midEQSlider, &highEQSlider })
    {
        slider->setSliderStyle(juce::Slider::Rotary);
        slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
        slider->setRange(-24.0, 24.0, 0.1);
        slider->setValue(0.0);
        slider->addListener(this);
    }

    // Waveform
    addAndMakeVisible(waveformDisplay);

    
    // Cue Buttons
    for (int i = 0; i < 8; ++i)
    {
        cueButtons[i].setColour(juce::TextButton::buttonColourId,
                                juce::Colours::darkgrey);
    
          cueButtons[i].addMouseListener(this, false);
          addAndMakeVisible(cueButtons[i]);
    }

    startTimer(200);
}

//==============================================================================
DeckGUI::~DeckGUI()
{
    stopTimer();
}

//==============================================================================
void DeckGUI::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(
        juce::ResizableWindow::backgroundColourId));
}

//==============================================================================

void DeckGUI::resized()
{
    auto area = getLocalBounds();
    int row = area.getHeight() / 14;
    
    bpmLabel.setBounds(10, 5, 120, 20);

    // PLAY / STOP
    playButton.setBounds(area.removeFromTop(row));
    stopButton.setBounds(area.removeFromTop(row));


    // VOLUME
    auto volArea = area.removeFromTop(row);
    volLabel.setBounds(volArea.removeFromLeft(60));
    volSlider.setBounds(volArea);


    // SPEED
    auto speedArea = area.removeFromTop(row);
    speedLabel.setBounds(speedArea.removeFromLeft(60));
    speedSlider.setBounds(speedArea);


    // POSITION
    auto posArea = area.removeFromTop(row);
    posLabel.setBounds(posArea.removeFromLeft(60));
    posSlider.setBounds(posArea);
    
    waveformDisplay.setBounds(area.removeFromTop(row * 2));

    // LOAD BUTTON ABOVE EQ
    loadButton.setBounds(area.removeFromTop(row));

    // EQ SECTION
    auto eqArea = area.removeFromTop(row * 3);
    int eqWidth = eqArea.getWidth() / 3;
    int knobHeight = eqArea.getHeight() - 20;

    lowEQSlider.setBounds(eqArea.getX(), eqArea.getY(), eqWidth, knobHeight);
    midEQSlider.setBounds(eqArea.getX() + eqWidth, eqArea.getY(), eqWidth, knobHeight);
    highEQSlider.setBounds(eqArea.getX() + eqWidth * 2, eqArea.getY(), eqWidth, knobHeight);

    //EQ SLIDER LABELS
    lowEQLabel.setBounds(eqArea.getX(), eqArea.getBottom() - 20, eqWidth, 20);
    midEQLabel.setBounds(eqArea.getX() + eqWidth, eqArea.getBottom() - 20, eqWidth, 20);
    highEQLabel.setBounds(eqArea.getX() + eqWidth * 2, eqArea.getBottom() - 20, eqWidth, 20);
    
   
    // CUE BUTTONS
    auto cueArea = area.removeFromTop(30);

    int size = 30;
    int spacing = cueArea.getWidth() / 8;

    for (int i = 0; i < 8; ++i)
    {
        cueButtons[i].setBounds(
            cueArea.getX() + i * spacing + spacing/2 - size/2,
            cueArea.getY()+10,
            size,
            size
        );
    }

    // SAME SIZE BUTTONS
    int buttonHeight = 30;

    clearCueButton.setBounds(
        10,
        cueArea.getBottom() + 20,
        getWidth()-20,
        buttonHeight
    );
}



//==============================================================================

void DeckGUI::buttonClicked(juce::Button* button)
{
    if (button == &playButton)
        player->start();

    else if (button == &stopButton)
        player->stop();

    else if (button == &loadButton)
    {
        fChooser.launchAsync(
            juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& chooser)
            {
                loadFile(juce::URL{ chooser.getResult() });
            });
    }

    else if (button == &clearCueButton)
    {
        std::vector<double> clearedCues(8, -1.0);
        player->setHotCues(clearedCues);
        setHotCues(clearedCues);
        if (onCuesChanged)
            onCuesChanged(clearedCues);
        sendDeckState();
    }

   
}

void DeckGUI::mouseUp(const juce::MouseEvent& e)
{
    for (int i = 0; i < 8; ++i)
    {
        if (e.eventComponent == &cueButtons[i] || e.originalComponent == &cueButtons[i])
        {
            auto cues = player->getHotCues();
            if (cues.size() < 8)
                cues.resize(8, -1);

            if (e.mods.isRightButtonDown())
            {
                // RIGHT click: MODIFY cue to current playback position
                player->setHotCue(i);
            }
            else
            {
                // LEFT click: jump if cue exists, else set it
                if (cues[i] >= 0)
                    player->jumpToHotCue(i);
                else
                    player->setHotCue(i);
            }

            // Update GUI & state
            setHotCues(player->getHotCues());
            sendDeckState();

            if (onCuesChanged)
                onCuesChanged(player->getHotCues());

            break; // no need to check other buttons
        }
    }
}
//==============================================================================


void DeckGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volSlider)  //Slider used to adjust audio volume
        player->setGain(slider->getValue());

    else if (slider == &speedSlider)
        player->setSpeed(slider->getValue());   //Slider used to change speed of audio

    else if (slider == &posSlider)
        player->setPositionRelative(slider->getValue()); //Slider used to adjust position of audio


    else if (slider == &lowEQSlider ||
             slider == &midEQSlider ||
             slider == &highEQSlider)
    {
        float low  = lowEQSlider.getValue();
        float mid  = midEQSlider.getValue();
        float high = highEQSlider.getValue();

        player->setLowEQ(low);
        player->setMidEQ(mid);
        player->setHighEQ(high);

        if (onEQChanged)
            onEQChanged(low, mid, high);
    }

    sendDeckState();   // 🔥 ADD THIS
}

//==============================================================================
bool DeckGUI::isInterestedInFileDrag(const juce::StringArray&)
{
    return true;
}

void DeckGUI::filesDropped(const juce::StringArray& files, int, int)
{
    if (files.size() == 1)
        loadFile(juce::URL{ juce::File{ files[0] } });
    
    bpm = estimateBPM(files[0]);
    bpmLabel.setText("BPM: " + juce::String(bpm), juce::dontSendNotification);
}

//==============================================================================
void DeckGUI::loadFile(juce::URL audioURL)
{
    // SAVE CURRENT TRACK BEFORE SWITCHING
    if (currentTrack.isNotEmpty())
        sendDeckState();

    player->loadURL(audioURL);
    waveformDisplay.loadURL(audioURL);
    calculateBPM(audioURL);

    currentTrack = audioURL.toString(true);

    if (trackStates.count(currentTrack))
    {
        auto& s = trackStates[currentTrack];

        volSlider.setValue(s.gain, juce::dontSendNotification);
        speedSlider.setValue(s.speed, juce::dontSendNotification);
        posSlider.setValue(s.position, juce::dontSendNotification);

        lowEQSlider.setValue(s.lowEQ, juce::dontSendNotification);
        midEQSlider.setValue(s.midEQ, juce::dontSendNotification);
        highEQSlider.setValue(s.highEQ, juce::dontSendNotification);

        player->setGain(s.gain);
        player->setSpeed(s.speed);
        player->setPositionRelative(s.position);

        player->setLowEQ(s.lowEQ);
        player->setMidEQ(s.midEQ);
        player->setHighEQ(s.highEQ);

        player->setHotCues(s.hotCues);
        setHotCues(s.hotCues);
    }
    else
    {
        // NEW TRACK → RESET STATE

        volSlider.setValue(1.0, juce::dontSendNotification);
        speedSlider.setValue(1.0, juce::dontSendNotification);
        posSlider.setValue(0.0, juce::dontSendNotification);

        lowEQSlider.setValue(0.0, juce::dontSendNotification);
        midEQSlider.setValue(0.0, juce::dontSendNotification);
        highEQSlider.setValue(0.0, juce::dontSendNotification);

        player->setGain(1.0);
        player->setSpeed(1.0);
        player->setPositionRelative(0.0);

        player->setLowEQ(0.0);
        player->setMidEQ(0.0);
        player->setHighEQ(0.0);

        player->clearHotCues();
        setHotCues(player->getHotCues());

        // IMPORTANT: create fresh state
        DeckState s;
        s.gain = 1.0;
        s.speed = 1.0;
        s.position = 0.0;
        s.lowEQ = 0.0;
        s.midEQ = 0.0;
        s.highEQ = 0.0;
        s.hotCues = player->getHotCues();

        trackStates[currentTrack] = s;
    }
    if (onTrackLoaded)
        onTrackLoaded(audioURL);
}



//==============================================================================
void DeckGUI::timerCallback()
{
    double pos = player->getPositionRelative();
    waveformDisplay.setPositionRelative(pos);
    posSlider.setValue(pos, juce::dontSendNotification);
}


//==============================================================================
void DeckGUI::setHotCues(const std::vector<double>& cues)
{
    for (int i = 0; i < 8; ++i)
    {
        if (i < cues.size() && cues[i] >= 0)
            cueButtons[i].setColour(
                juce::TextButton::buttonColourId,
                juce::Colours::green);
        else
            cueButtons[i].setColour(
                juce::TextButton::buttonColourId,
                juce::Colours::darkgrey);
    }
}
//==============================================================================
std::vector<double> DeckGUI::getHotCuesFromPlayer()
{
    return player->getHotCues();
}

//==============================================================================
void DeckGUI::setEQValues(float low, float mid, float high)
{
    lowEQSlider.setValue(low, juce::dontSendNotification);
    midEQSlider.setValue(mid, juce::dontSendNotification);
    highEQSlider.setValue(high, juce::dontSendNotification);

    player->setLowEQ(low);
    player->setMidEQ(mid);
    player->setHighEQ(high);
}


void DeckGUI::sendDeckState()
{
    DeckState s;

    s.gain = volSlider.getValue();
    s.speed = speedSlider.getValue();
    s.position = posSlider.getValue();

    s.lowEQ = lowEQSlider.getValue();
    s.midEQ = midEQSlider.getValue();
    s.highEQ = highEQSlider.getValue();

    s.hotCues = player->getHotCues();

    if (currentTrack.isNotEmpty())
        trackStates[currentTrack] = s;

    if (onDeckStateChanged)
        onDeckStateChanged(s);
}

void DeckGUI::setGain(float g)
{
    volSlider.setValue(g, juce::dontSendNotification);
    player->setGain(g);
}

void DeckGUI::setSpeed(float s)
{
    speedSlider.setValue(s, juce::dontSendNotification);
    player->setSpeed(s);
}

void DeckGUI::setPosition(float p)
{
    posSlider.setValue(p, juce::dontSendNotification);
    player->setPositionRelative(p);
}
double DeckGUI::estimateBPM(juce::String file)
{
    juce::AudioFormatManager manager;
    manager.registerBasicFormats();

    std::unique_ptr<juce::AudioFormatReader> reader(manager.createReaderFor(file));

    if (reader == nullptr)
        return 0;

    double sampleRate = reader->sampleRate;

    int numSamples = std::min((int)reader->lengthInSamples, 44100 * 10);

    juce::AudioBuffer<float> buffer(1, numSamples);
    reader->read(&buffer, 0, numSamples, 0, true, false);

    int hop = 1024;
    std::vector<float> energy;

    for (int i = 0; i < numSamples - hop; i += hop)
    {
        float sum = 0;

        for (int j = 0; j < hop; j++)
        {
            float s = buffer.getSample(0, i + j);
            sum += s * s;
        }

        energy.push_back(sum);
    }

    int peaks = 0;

    for (int i = 1; i < energy.size() - 1; i++)
    {
        if (energy[i] > energy[i-1] && energy[i] > energy[i+1])
            peaks++;
    }

    double seconds = (double)numSamples / sampleRate;
    double bpm = (peaks / seconds) * 60.0;

    return bpm;
}


void DeckGUI::calculateBPM(juce::URL audioURL)
{
    juce::File file = audioURL.getLocalFile();

    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();

    std::unique_ptr<juce::AudioFormatReader> reader(
        formatManager.createReaderFor(file));

    if (reader == nullptr)
        return;

    juce::int64 numSamples64 = reader->lengthInSamples;

    // Clamp to int for buffer sizes where required by API
    int numSamples = static_cast<int>(juce::jlimit<juce::int64>(0, static_cast<juce::int64>(std::numeric_limits<int>::max()), numSamples64));

    juce::AudioBuffer<float> buffer(reader->numChannels, numSamples);
    reader->read(&buffer, 0, numSamples, 0, true, true);

    int peaks = 0;

    for (int i = 1; i < numSamples; i++)
    {
        float threshold = 0.2f;

        if (buffer.getSample(0, i) > threshold &&
            buffer.getSample(0, i - 1) <= threshold)
        {
            peaks++;
        }
    }

    double seconds = static_cast<double>(numSamples) / static_cast<double>(reader->sampleRate);

    if (seconds > 0)
        bpm = (peaks / seconds) * 60.0;
    
    if (bpm < 60 || bpm > 200)
        bpm = 120;

    bpmLabel.setText("BPM: " + juce::String((int)bpm), juce::dontSendNotification);
}


