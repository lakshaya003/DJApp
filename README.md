# OtoDecks – DJ Audio Application

A desktop DJ application developed in C++ using the JUCE framework as my final coursework project for Object-Oriented Programming.

## Overview

OtoDecks is a DJ-style audio application that allows users to load and play audio tracks using two independent decks.

The project was developed to apply object-oriented programming concepts to a larger software application, including classes, encapsulation, object interaction and modular program design.

## Features

- Two independent DJ decks
- Audio track loading and playback
- Play, pause and stop controls
- Track position and playback controls
- Volume and speed controls
- Waveform display
- Playlist management
- Interactive graphical user interface
- Audio file handling

## Technologies

- C++
- JUCE Framework
- CMake
- Projucer
- Xcode

## Object-Oriented Programming

This project demonstrates the application of object-oriented programming concepts including:

- Classes and objects
- Encapsulation
- Inheritance
- Composition
- Object interaction
- Modular software design
- Separation of responsibilities

The application is structured into separate components for audio playback, deck controls, playlist management, waveform display and the main application interface.

## Project Structure

```text
OtoDecks-DJApp/
│
├── Source/
│   ├── Main.cpp
│   ├── MainComponent.cpp
│   ├── MainComponent.h
│   ├── DeckGUI.cpp
│   ├── DeckGUI.h
│   ├── DJAudioPlayer.cpp
│   ├── DJAudioPlayer.h
│   ├── PlaylistComponent.cpp
│   ├── PlaylistComponent.h
│   ├── WaveformDisplay.cpp
│   ├── WaveformDisplay.h
│   └── Track.h
│
├── JuceLibraryCode/
├── OtoDecks.jucer
├── CMakeLists.txt
└── README.md

```




## How to Build and Run

### Requirements

- macOS
- Xcode
- CMake
- JUCE

### Using CMake

Clone the repository:
```bash
git clone https://github.com/lakshaya003/OtoDecks-DJApp.git
```
```bash
cd OtoDecks-DJApp
```
Generate the Xcode project:
```bash
cmake -G "Xcode" -B build .
```
Build the application:
```bash
cmake --build build --config Debug
```
The generated application will be located in the build directory.

Alternatively, open the generated Xcode project in Xcode and run the application.
