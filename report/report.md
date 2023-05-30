---
title: Autonomous forklift
---

# Introduction
This project was developed for the CS-356 Making Intelligent Things course at EPFL. The team members are Loïc Misenta, Hadrien Saigot Forest, Inés Araujo Cañas, Athena Papageorgiou Koufidou, Kalil Sama Bouzigues and Dylan Vairoli.

# Overview
The autonomous forklift is a project aimed at automating the movement of packets within a facility. The forklift is manually loaded with a single packet and then it uses a camera to read and process the QR code on the packet. The QR code contains information about the packet's intended location in the facility. The forklift then moves in a straight line to the designated location and places the packet on the ground. Upon completion, the forklift returns to its starting position, ready to repeat the process with another packet.

![Forklift](res/forklift.png)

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

### Microcontrollers
- ESP32-CAM-MB, USB-to-serial interface for ESP32-CAM
- ESP32-CAM Development Board incl. OV2640 camera module
- ESP8266
- Arduino Uno



# Tools
For this project, we used a Prusa 3d printer and a laser cutter, both available at [The SPOT](https://www.epfl.ch/education/educational-initiatives/discovery-learning-program-2/prototyping/page-111858-en-html/) at EPFL.. The 3d printer was used to print the wheels and structures for cable and electronic components management, while the laser cutter was used to create the base platform, boxes and forks. Other tools needed for this project include a soldering iron, a multimeter, a screwdriver and other basic tools.
The software you are going to need is the Arduino IDE and a text editor of your choice.
<!-- List of required tools would go here, e.g. laser cutter, 3d printer etc., perhaps also a note about were to obtain them or where to find access to them -->

# Safety

<!-- Possible hazards associated with the project and safety precautions to take go here -->


# Assembly

## Hardware

### Mecanum wheels

To create the base platform and wheels, we followed the [Mecanum Wheels Robot tutorial](https://howtomechatronics.com/projects/arduino-mecanum-wheels-robot/) from [howtomechatronics.com](howtomechatronics.com). 
![Mecanum wheels](res/Mecanum-Wheel-3D-Model-Exploaded-View-768x419.webp)

### Forks


### Base platform
![Base platform](res/mecanum_model.png)

## Electronics

### Connecting stepper motors to microcontrollers

#### Step 1: Gather Components
To connect the five stepper motors to the microcontroller, you will need the following components:
- Arduino Uno board
- Stepper driver shield
- Stepper motors
- Jumper wires
- Power supply

#### Step 2: Mount the Stepper Driver Shield
Carefully attach the stepper driver shield onto the Arduino Uno board. Ensure that it is properly aligned and securely connected to the header pins.

#### Step 3: Identify Pinout and Connections
Refer to the documentation or pinout diagrams of the stepper driver shield and stepper motors to identify the required connections.

#### Step 4: Connect Power Supply
The stepper motors require a separate power supply, so we need to connect the battery to the appropriate terminals on the Arduino Uno.

#### Step 5: Connect Stepper Motors to Stepper Driver Shield
Using jumper wires, connect the stepper motors to the stepper driver shield. Identify the motor connection terminals on the shield and connect the corresponding wires from each stepper motor. 

## Software

### QR code recognition
The QR code handling is a big part of the project. The way is work is the following. The ESP32-
CAM scan the QR Code present on the box, send the id number of the box to the computer 
which has a .csv file with all the data that corresponds to the box, then send the placement of 
the box to the ESP8266 that can after move appropriately given the information that was in the 
.csv file. The ESP8266 is also responsible for telling the ESP32-CAM to start scanning QR code.

![QR code recognition](res/Capture.png)

#### Implementation
There is 3 files : QR_CODE_CSV_2.ino, data.csv, server.js

##### QR_CODE_CSV_2.ino
In the Arduino file there is multiple sections.  
The first section is the configuration of the server of the ESP32, the connection to the server 
of the computer, the initialisation of camera and the handling of HTTP request coming from the 
ESP8266. 
The second one is the handling of the QR code scan. In this section the scanning will begin 
only if the ESP8266 want a scan. If so it will search for a QR code and if it finds one, it send the 
id found by an HTTP request to the server running on the computer. If there is no error a flash 
will be done to have a visual confirmation that the id was correctly sent. 
The third part is where the server, the client, the camera are all setup correctly to handle all 
situation

##### data.csv
This file contains a table of 3 columns : id, type and description. The id is used to know what 
box it is and where it is going, the type and the description are for the display on the webpage 
to know what is inside. 

##### server.js
This is where the local server on the computer is setup. When it received an http request with 
the id, it will scan each row of the csv file to get all the information needed to send to ESP8266.

#### Problems encountered
The main problem that I have encountered is the scanning of the QR Code. I spent a lot of time 
finding and understanding the libraries for scanning. There were many of them so I have to tried 
many to find the best. In this project we wanted to scan quick, also the main question was : 
“What do I put in my QR Code ?”. At first I tried to put a JSON text but the camera detect it very 
slowly so I tried to find some compression algorithms like “shoco” which compress little string 
but not efficient. Finally I found a way to have only a little information on the QR, an id, and all 
the rest on a csv file on the computer. But to do this I have to learn JavaScript and how to create 
a server, with Node in my case.  
Another problem was the voltage of the ESP32-CAM. This one randomly give an infinite loop of 
error misunderstanding. At first I was thinking it was my code, so I spent few days to recode all. 
After a deep search I found that this ESP32-CAM needs 5V and not 3V when it used a lot of 
resources, like QR Code scanning. But I was using my ESP8266 to send, and decode code so 
it was relies with the 3V of the ESP8266. 
I wrote these line for you to know where I spent my time and to help others students in the 
future to not spending weeks and weeks to debug.

### Navigation
There are several navigation options that can be used to guide the vehicle to the correct path. Since the forklift will be moving in a known facility, we decided to use a form of graph-based navigation, i.e. to divide the facility into a grid of possible positions or nodes, with edges connecting the nodes representing possible paths that the forklift can take. The forklift can use this graph to find the shortest path to a destination node based on its current position and the instructions associated with each node. This approach is simple and easy to implement, as it does not require complex sensors or computer vision algorithms and efficient, as the graph can be precomputed and stored, making the navigation process faster. 

#### Implementation
To control the stepper motors, we used the `<AccelStepper.h>` library. The library provides functions to set the speed and acceleration of the motors, as well as functions to move the motors a specified number of steps. We used the `runSpeed()` function to move the motors at a constant speed for a specified amount of time. We then programmed the moves necessary for the forklift to move from the starting position to any node in the graph. For example to move to the position in Row 1 of our grid, on the left, we used the following code:

```c++
moveToSidePositionAndReturn(deliverLeft, Row1);
void moveToSidePositionAndReturn(void (*deliver)(), Row row)
{
  setRow(row);
  setDirection(Front);
  move(length);
  delay(1000);
  deliver();
  setDirection(Back);
  move(length);
  delay(3000);
}
```


# Conclusion