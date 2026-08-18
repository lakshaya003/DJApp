/*
  ==============================================================================

    PlaylistComponent.h
    Created: 28 Feb 2026 11:11:25am
    Author:  Lakshaya Rajakumaran

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include <vector>
#include <string>
#include "DeckGUI.h"
#include "Track.h"

//==============================================================================
/*
*/
class PlaylistComponent  :  public Component,public TableListBoxModel,public Button::Listener
{
public:
    PlaylistComponent(DeckGUI* deck1, DeckGUI* deck2);
    ~PlaylistComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    
    int getNumRows() override;
    void paintRowBackground(Graphics & g, int rowNumber, int width, int height, bool rowIsSelected) override;
    void paintCell(Graphics & g, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;

    Component* refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component *existingComponentToUpdate) override;
    
    void buttonClicked(Button * button) override;

    void addTrack(juce::File file);

    void saveLibrary();
    void loadLibrary();
    
    void setDecks(DeckGUI* deck1, DeckGUI* deck2);
    

    
private:
    TableListBox tableComponent;
    std::vector<std::string> trackTitles;
    
   
    
    TextButton addTrackButton {"Add Track"};
    juce::FileChooser fileChooser{"Select a track..."};
    
    juce::AudioFormatManager formatManager;
    std::vector<Track> trackLibrary;
    DeckGUI* deckGUI1 = nullptr;
    DeckGUI* deckGUI2 = nullptr;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PlaylistComponent)
};
