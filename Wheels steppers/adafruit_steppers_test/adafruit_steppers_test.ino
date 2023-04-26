#include <Adafruit_PWMServoDriver.h>

// Define pin connections & motor's steps per revolution
const int stepsPerRevolution = 200;

const int stepperDir0 = 0;
const int stepperStep0 = 1;
const int stepperDir1 = 2;
const int stepperStep1 = 3;
const int stepperDir2 = 4;
const int stepperStep2 = 5;

Adafruit_PWMServoDriver myServo = Adafruit_PWMServoDriver();

void setup()
{
	// Declare pins as Output
  Serial.begin(9600);
  myServo.begin();
  myServo.setPWMFreq(1600);
  delay(10);
}

void loop()
{
	// Set motor direction clockwise
	myServo.setPWM(stepperDir0, 4096, 0);
	myServo.setPWM(stepperDir1, 4096, 0);
	myServo.setPWM(stepperDir2, 4096, 0);

	// Spin motor
	for(int x = 0; x < stepsPerRevolution; x++)
	{
	  myServo.setPWM(stepperStep0, 4096, 0);
    myServo.setPWM(stepperStep1, 4096, 0);
	  myServo.setPWM(stepperStep2, 4096, 0);

		delayMicroseconds(2000);
	  myServo.setPWM(stepperStep0, 0, 4096);
    myServo.setPWM(stepperStep1, 0, 4096);
	  myServo.setPWM(stepperStep2, 0, 4096);
		delayMicroseconds(2000);
	}
	delay(1000); // Wait a second
	
	// Set motor direction counterclockwise
	myServo.setPWM(stepperDir0, 0, 4096);

	// Spin motor
	for(int x = 0; x < stepsPerRevolution; x++)
	{
    myServo.setPWM(stepperStep0, 4096, 0);
    myServo.setPWM(stepperStep1, 4096, 0);
	  myServo.setPWM(stepperStep2, 4096, 0);		
    delayMicroseconds(2000);
	  myServo.setPWM(stepperStep0, 0, 4096);
    myServo.setPWM(stepperStep1, 0, 4096);
	  myServo.setPWM(stepperStep2, 0, 4096);
		delayMicroseconds(2000);
	}
  
	delay(3000); // Wait a second
}