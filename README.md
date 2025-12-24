# Dancing Christmas

This project shows how to create a dancing Christmas tree that syncs to any song using an Arduino and associated modules.

## Parts List

These components can be substituted with alternatives, but this is what I used for my build:

- Elegoo Uno R3 ATmega328P board (Arduino compatible)
- MSGEQ7 spectrum analyzer IC
- SainSmart 8-channel 5V relay board
- Push button switches
- 22 AWG wire
- RCA to 3.5mm aux cable
- Christmas lights

## Hardware Setup

![](assets/schematic.png)

## Software

The Arduino code, `main.ino`, implements a three-mode Christmas light controller:

**Mode 0: Off** - All lights are turned off

**Mode 1: Audio Reactive** - Lights respond to music using the MSGEQ7 spectrum analyzer
- Reads audio frequency data from left and right channels
- Calculates average energy across all 7 frequency bands  
- Controls 4 relay channels based on energy thresholds (200, 350, 500, 650)
- Higher audio energy activates more light channels

**Mode 2: On** - All lights stay on continuously

Use the push button to cycle between modes. The system reads audio input through RCA/aux cable and converts frequency data into relay control signals that switch the Christmas lights on and off in sync with the music.

## Images

Overall system showing all connections:  
![](assets/system.png)

Elegoo board with all wiring completed:  
![](assets/arduino.png)

Breadboard used for centralized module connections:  
![](assets/breadboard.png)

MSGEQ7 module for audio frequency analysis:  
![](assets/msgeq7.png)

Relay board controlling the Christmas lights:  
![](assets/relay.png)  