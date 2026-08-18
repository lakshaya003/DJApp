/*
  ==============================================================================

    Track.h
    Created: 2 Mar 2026 1:53:26am
    Author:  Lakshaya Rajakumaran

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

struct Track
{
    juce::String title;
    juce::String filePath;
    double duration = 0.0;

    // Hot cues
    std::vector<double> hotCues = std::vector<double>(8, -1);

    // EQ settings
    float lowEQ = 0.0f;
    float midEQ = 0.0f;
    float highEQ = 0.0f;

    // Slider positions
    float gain = 1.0f;    // volSlider
    float speed = 1.0f;   // speedSlider
    float position = 0.0f; // posSlider

    // Deck assignment
    bool inDeck1 = false;
    bool inDeck2 = false;
};
