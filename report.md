Autonomous forklift
===================

# Introduction
The autonomous forklift is a project aimed at automating the movement of packets within a facility. The forklift is manually loaded with a single packet and then it uses a camera to read and process the QR code on the packet. The QR code contains information about the packet's intended location in the facility. The forklift then moves in a straight line to the designated location and places the packet on the ground. Upon completion, the forklift returns to its starting position, ready to repeat the process with another packet.

<!-- Add hyperlinks to materials -->
# Materials 
## Forklift
### Wheels
- 5 NEMA17-04 stepper motors
- 5 stepper drivers
- Battery
### Forks
- Machifit 15pcs 400mm Optical Axis Guide Bearing Housings Linear Rail Shaft Support Screws Set
- Adafruit 16-Channel 12-bit PWM/Servo Driver I2C interface
### Navigation
- 3 end switches
- 2 IR line tracking sensor with digital output
### Microcontrollers
- ESP32-CAM-MB, USB-to-serial interface for ESP32-CAM
- 1 ESP32-CAM Development Board incl. OV2640 camera module
- Two ESP8266

## Facility
- 2 meters of 3mm thick steel wire
- M4 bolts (45mm long) and nuts
- M3 bolts (12mm long)

# Tools
<!-- List of required tools would go here, e.g. laser cutter, 3d printer etc., perhaps also a note about were to obtain them or where to find access to them -->

# Safety
<!-- Possible hazards associated with the project and safety precautions to take go here -->

# Assembly
## Hardware
### Mecanum wheels
### Forks
### Base platform

## Software
### QR code recognition
### Navigation

# Conclusion