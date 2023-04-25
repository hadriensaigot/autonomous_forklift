// Define pin connections & motor's steps per revolution
const int dirPin = 12;
const int stepPin = 13;
const int stepsPerRevolution = 200;

void setup()
{
	// Declare pins as Output
	pinMode(stepPin, OUTPUT);
	pinMode(dirPin, OUTPUT);
}

void loop()
{
	// Set motor direction clockwise
  digitalWrite(dirPin, HIGH);

	// Spin motor slowly
	for(int x = 0; x < stepsPerRevolution; x++)
	{
		digitalWrite(stepPin, HIGH);
		delayMicroseconds(2000);
		digitalWrite(stepPin, LOW);
		delayMicroseconds(2000);
	}
	delay(1000); // Wait a second
	
	// Set motor direction counterclockwise
	digitalWrite(dirPin, LOW);

	// Spin motor quickly
	for(int x = 0; x < stepsPerRevolution; x++)
	{
		digitalWrite(stepPin, HIGH);
		delayMicroseconds(2000);
		digitalWrite(stepPin, LOW);
		delayMicroseconds(2000);
	}
  
	delay(3000); // Wait 3 seconds
}