#include <Adafruit_PWMServoDriver.h>

// Define pin connections & motor's steps per revolution
const int dirPin = 12;
const int stepPin = 13;
const int stepsPerRevolution = 200;

const int stepperDir0 = 0;
const int stepperStep0 = 1;

Adafruit_PWMServoDriver myServo = Adafruit_PWMServoDriver();

uint8_t servonum = 0;
uint8_t numberOfServos = 6;

void loop() {
  for (uint16_t pulselen = SERVOMIN; pulselen < SERVOMAX; pulselen++){
    myServo.setPWM(servonum, 0, pulselen);
  }
  delay(500);
  for (uint16_t pulselen = SERVOMAX; pulselen > SERVOMIN; pulselen--){
    myServo.setPWM(servonum, 0, pulselen);
  }
  delay(500);
  
  servonum ++;
  if (servonum > numberOfServos-1) 
     servonum = 0;

void setup()
{
	// Declare pins as Output
	pinMode(stepPin, OUTPUT);
	pinMode(dirPin, OUTPUT);

  Serial.begin(9600);
  myServo.begin();
  myServo.setPWMFreq(60);
  delay(10);
}

void loop()
{
	// Set motor direction clockwise
	myServo.setPWM(stepperDir0, 4096, 0);

	// Spin motor slowly
	for(int x = 0; x < stepsPerRevolution; x++)
	{
	  myServo.setPWM(stepperStep0, 4096, 0);
		delayMicroseconds(2000);
	  myServo.setPWM(stepperStep0, 0, 4096);
		delayMicroseconds(2000);
	}
	delay(1000); // Wait a second
	
	// Set motor direction counterclockwise
	myServo.setPWM(stepperDir0, 0, 4096);

	// Spin motor quickly
	for(int x = 0; x < stepsPerRevolution; x++)
	{
	  myServo.setPWM(stepperStep0, 4096, 0);
		delayMicroseconds(2000);
	  myServo.setPWM(stepperStep0, 0, 4096);
		delayMicroseconds(2000);
	}
  
	delay(3000); // Wait a second
}