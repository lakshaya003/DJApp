/*
  ==============================================================================

    PlaylistComponent.cpp
    Created: 28 Feb 2026 11:11:25am
    Author:  Lakshaya Rajakumaran

  ==============================================================================
*/
#include <JuceHeader.h>
#include "PlaylistComponent.h"

//==============================================================================
PlaylistComponent::PlaylistComponent(DeckGUI* deck1, DeckGUI* deck2)
{
    deckGUI1 = deck1;
    deckGUI2 = deck2;

    formatManager.registerBasicFormats();

    addAndMakeVisible(addTrackButton);
    addTrackButton.addListener(this);
    

    tableComponent.setRowHeight(35);
    tableComponent.getHeader().addColumn("Track title", 1, 300);
    tableComponent.getHeader().addColumn("Duration", 2, 150);
    tableComponent.getHeader().addColumn("Deck 1", 3, 100);
    tableComponent.getHeader().addColumn("Deck 2", 4, 100);
    tableComponent.getHeader().addColumn("Delete", 5, 80);

    tableComponent.setModel(this);
    addAndMakeVisible(tableComponent);

    loadLibrary();
    
}

PlaylistComponent::~PlaylistComponent(){}

//==============================================================================
void PlaylistComponent::paint (juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}


void PlaylistComponent::resized()
{
    int buttonHeight = 30;

    addTrackButton.setBounds(0, 0, getWidth(), buttonHeight);

    tableComponent.setBounds(
        0,
        buttonHeight,
        getWidth(),
        getHeight() - buttonHeight
    );

    // Make columns fill the table width
    auto width = tableComponent.getWidth();

    tableComponent.getHeader().setColumnWidth(1, width * 0.45); // Track name
    tableComponent.getHeader().setColumnWidth(2, width * 0.20); // Duration
    tableComponent.getHeader().setColumnWidth(3, width * 0.175); // Deck 1
    tableComponent.getHeader().setColumnWidth(4, width * 0.175); // Deck 2
}

//==============================================================================
int PlaylistComponent::getNumRows()
{
    return trackLibrary.size();
}

void PlaylistComponent::paintRowBackground(Graphics & g,
                                           int rowNumber,
                                           int width,
                                           int height,
                                           bool rowIsSelected)
{
    g.fillAll(rowIsSelected ? Colours::orange : Colours::darkgrey);
}

void PlaylistComponent::paintCell(Graphics & g,
                                  int rowNumber,
                                  int columnId,
                                  int width,
                                  int height,
                                  bool)
{
    if (rowNumber >= trackLibrary.size()) return;

    if (columnId == 1)
        g.drawText(trackLibrary[rowNumber].title,
                   2, 0, width - 4, height,
                   Justification::centredLeft, true);

    if (columnId == 2)
        g.drawText(juce::String(trackLibrary[rowNumber].duration, 2) + " sec",
                   2, 0, width - 4, height,
                   Justification::centredLeft, true);
}

//==============================================================================
Component* PlaylistComponent::refreshComponentForCell(int rowNumber,
                                                      int columnId,
                                                      bool,
                                                      Component* existingComponentToUpdate)
{
    if (columnId == 3 || columnId == 4)
    {
        TextButton* btn = dynamic_cast<TextButton*>(existingComponentToUpdate);

        if (btn == nullptr)
        {
            juce::String text = (columnId == 3) ? "Deck 1" : "Deck 2";
            btn = new TextButton(text);
            btn->setComponentID(std::to_string(rowNumber));
            btn->addListener(this);
        }

        if (columnId == 3 && trackLibrary[rowNumber].inDeck1)
            btn->setColour(TextButton::buttonColourId, Colours::green);
        else if (columnId == 4 && trackLibrary[rowNumber].inDeck2)
            btn->setColour(TextButton::buttonColourId, Colours::green);
        else
            btn->setColour(TextButton::buttonColourId, Colours::darkgrey);

        return btn;
    }
    if (columnId == 5)
    {
        TextButton* btn = dynamic_cast<TextButton*>(existingComponentToUpdate);

        if (btn == nullptr)
        {
            btn = new TextButton("Delete");
            btn->setComponentID(std::to_string(rowNumber));
            btn->addListener(this);
        }

        return btn;
    }

    return existingComponentToUpdate;
}

//==============================================================================
void PlaylistComponent::buttonClicked(Button* button)
{
   
    if (button == &addTrackButton)
    {
        fileChooser.launchAsync(FileBrowserComponent::openMode |
                                FileBrowserComponent::canSelectFiles,
        [this](const FileChooser& chooser)
        {
            auto file = chooser.getResult();
            if (file.existsAsFile())
                addTrack(file);
        });
        return;
    }
    
    

    int row = std::stoi(button->getComponentID().toStdString());
    juce::File file(trackLibrary[row].filePath);
    juce::URL url{file};
    
  
    
    // ======================
    // LOAD TO DECK 1
    // ======================
    if (button->getButtonText() == "Deck 1")
    {
        for (auto& t : trackLibrary)
            t.inDeck1 = false;

        deckGUI1->loadFile(url);

        // restore sliders
        deckGUI1->setGain(trackLibrary[row].gain);
        deckGUI1->setSpeed(trackLibrary[row].speed);
        deckGUI1->setPosition(trackLibrary[row].position);

        // restore EQ
        deckGUI1->setEQValues(trackLibrary[row].lowEQ,
                              trackLibrary[row].midEQ,
                              trackLibrary[row].highEQ);

        // restore cues
        deckGUI1->setHotCues(trackLibrary[row].hotCues);

        
        // Listen for updates
        deckGUI1->onCuesChanged = [this, row](const std::vector<double>& cues)
        {
            trackLibrary[row].hotCues = cues;
            saveLibrary();
        };
        
        deckGUI1->onEQChanged = [this, row](float low, float mid, float high)
        {
            trackLibrary[row].lowEQ = low;
            trackLibrary[row].midEQ = mid;
            trackLibrary[row].highEQ = high;
            saveLibrary();
        };

        deckGUI1->onDeckStateChanged = [this, row](const DeckGUI::DeckState& s)
        {
            trackLibrary[row].gain = s.gain;
            trackLibrary[row].speed = s.speed;
            trackLibrary[row].position = s.position;
            saveLibrary();
        };

        saveLibrary();
    }

    // ======================
    // LOAD TO DECK 2
    // ======================
    else if (button->getButtonText() == "Deck 2")
    {
        for (auto& t : trackLibrary)
            t.inDeck2 = false;

        trackLibrary[row].inDeck2 = true;

        deckGUI2->loadFile(url);

        // restore sliders
        deckGUI2->setGain(trackLibrary[row].gain);
        deckGUI2->setSpeed(trackLibrary[row].speed);
        deckGUI2->setPosition(trackLibrary[row].position);

        // restore EQ
        deckGUI2->setEQValues(trackLibrary[row].lowEQ,
                              trackLibrary[row].midEQ,
                              trackLibrary[row].highEQ);

        // restore cues
        deckGUI2->setHotCues(trackLibrary[row].hotCues);
        // Listen for updates
        deckGUI2->onCuesChanged = [this, row](const std::vector<double>& cues)
        {
            trackLibrary[row].hotCues = cues;
            saveLibrary();
        };
        
        deckGUI2->onEQChanged = [this, row](float low, float mid, float high)
        {
            trackLibrary[row].lowEQ = low;
            trackLibrary[row].midEQ = mid;
            trackLibrary[row].highEQ = high;
            saveLibrary();
        };

        deckGUI2->onDeckStateChanged = [this, row](const DeckGUI::DeckState& s)
        {
            trackLibrary[row].gain = s.gain;
            trackLibrary[row].speed = s.speed;
            trackLibrary[row].position = s.position;
            saveLibrary();
        };

        saveLibrary();
    }
    
    if (button->getButtonText() == "Delete")
    {
        int row = std::stoi(button->getComponentID().toStdString());

        trackLibrary.erase(trackLibrary.begin() + row);

        saveLibrary();
        tableComponent.updateContent();
        tableComponent.repaint();

        return;
    }

    tableComponent.repaint();
}

//==============================================================================
void PlaylistComponent::addTrack(juce::File file)
{
    for (auto& t : trackLibrary)
        if (t.filePath == file.getFullPathName())
            return; // prevent duplicates

    Track newTrack;

    newTrack.filePath = file.getFullPathName();
    newTrack.title = file.getFileNameWithoutExtension();

    newTrack.inDeck1 = false;
    newTrack.inDeck2 = false;

    newTrack.gain = 1.0f;
    newTrack.speed = 1.0f;
    newTrack.position = 0.0f;

    newTrack.lowEQ = 0.0f;
    newTrack.midEQ = 0.0f;
    newTrack.highEQ = 0.0f;

    newTrack.hotCues.assign(8, -1);
    std::unique_ptr<juce::AudioFormatReader> reader(
        formatManager.createReaderFor(file));

    if (reader != nullptr)
        newTrack.duration = reader->lengthInSamples / reader->sampleRate;

    trackLibrary.push_back(newTrack);

    saveLibrary();
    tableComponent.updateContent();
}

//==============================================================================
void PlaylistComponent::saveLibrary()
{
    juce::Array<juce::var> jsonArray;

    for (auto& t : trackLibrary)
    {
        juce::DynamicObject* obj = new juce::DynamicObject();

        obj->setProperty("title", t.title);
        obj->setProperty("filePath", t.filePath);
        obj->setProperty("duration", t.duration);

        // Hot cues
        juce::Array<juce::var> cueArray;
        for (auto cue : t.hotCues)
            cueArray.add(cue);
        obj->setProperty("hotCues", cueArray);

        // EQ
        obj->setProperty("lowEQ", t.lowEQ);
        obj->setProperty("midEQ", t.midEQ);
        obj->setProperty("highEQ", t.highEQ);

        // Slider positions
        obj->setProperty("gain", t.gain);
        obj->setProperty("speed", t.speed);
        obj->setProperty("position", t.position);

        obj->setProperty("inDeck1", t.inDeck1);
        obj->setProperty("inDeck2", t.inDeck2);

        jsonArray.add(juce::var(obj));
    }

    juce::File file =
        juce::File::getSpecialLocation(
            juce::File::userDocumentsDirectory)
        .getChildFile("library.json");

    file.replaceWithText(juce::JSON::toString(jsonArray));
}

//==============================================================================
void PlaylistComponent::loadLibrary()
{
    trackLibrary.clear();

    juce::File file =
        juce::File::getSpecialLocation(
            juce::File::userDocumentsDirectory)
        .getChildFile("library.json");

    if (!file.existsAsFile())
        return;

    juce::var result = juce::JSON::parse(file);

    if (!result.isArray())
        return;

    for (auto& item : *result.getArray())
    {
        Track t;

        t.title = item.getProperty("title", "").toString();
        t.filePath = item.getProperty("filePath", "").toString();
        t.duration = (double)item.getProperty("duration", 0.0);

        // Hot cues
        t.hotCues.clear();
        if (item.hasProperty("hotCues"))
        {
            auto* cueArray = item["hotCues"].getArray();
            if (cueArray != nullptr)
                for (auto& c : *cueArray)
                    t.hotCues.push_back((double)c);
        }
        while (t.hotCues.size() < 8)
            t.hotCues.push_back(-1);
        if (t.hotCues.size() > 8)
            t.hotCues.resize(8);

        // EQ
        t.lowEQ = (float)item.getProperty("lowEQ", 0.0);
        t.midEQ = (float)item.getProperty("midEQ", 0.0);
        t.highEQ = (float)item.getProperty("highEQ", 0.0);

        // Sliders
        t.gain = (float)item.getProperty("gain", 1.0f);
        t.speed = (float)item.getProperty("speed", 1.0);
        t.position = (float)item.getProperty("position", 0.0);

        // Deck
        t.inDeck1 = item.getProperty("inDeck1", false);
        t.inDeck2 = item.getProperty("inDeck2", false);

        trackLibrary.push_back(t);
    }

    tableComponent.updateContent();
}

//==============================================================================
void PlaylistComponent::setDecks(DeckGUI* d1, DeckGUI* d2)
{
    deckGUI1 = d1;
    deckGUI2 = d2;
}
