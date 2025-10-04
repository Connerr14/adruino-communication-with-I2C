/*
Created By Conner Recoskie
Date: Nov, 23rd, 2023
Description: Two arduinos communicate.
The first arduino gets the button press, then sends the data to the
second arduino. The second ardiuno carries out the the motor movement
and light changes.
*/



// Receiver

#include <Wire.h>
#include <Servo.h>
Servo myservo;

int button1 = 2;
int button2 = 3;
int newPosition = 90;
int rgbRed = 11;
int rgbBlue = 12;
int rgbGreen = 13; 
int receivedValue;

void setup()
{
  Wire.begin(4); // join i2c bus (address optional for master)
  Serial.begin(9600);
  Wire.onReceive(receiveEvent); // register event
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);
  pinMode(rgbRed, OUTPUT);
  pinMode(rgbGreen, OUTPUT);
  pinMode(rgbBlue, OUTPUT);
  myservo.attach(4);
}


void loop()
{
  Serial.println(receivedValue);  
  // Process the received value (1 or 2)
  if (receivedValue == 1)
  {
     receivedValue = 0;
    // Code for button 1 press
    if (newPosition < 180)
    {
      newPosition += 45;
      moveServo(newPosition); // Move forward by 45 degrees
    }
    else
    {
      delay(500);
      newPosition = 0;
      transitionColors(); // Transition colors when at 180 degrees
    }
  }
  else if (receivedValue == 2)
  {
    receivedValue = 0;
    // Code for button 2 press
    if (newPosition > 0)
    {
      newPosition -= 45;
      moveServo(newPosition); // Move backward by 45 degrees
    }
    else
    {
      delay(500);
      newPosition = 180;
      transitionColors(); // Transition colors when at 0 degrees
    }
  }
}

// function that executes whenever data is received from master
// this function is registered as an event, see setup()
void receiveEvent(int button)
{
  receivedValue = Wire.read();
}

void moveServo(int value)
{
  myservo.write(value);
  delay(200);
  updateLEDColor(value);
}

void updateLEDColor(int position)
{
  int redValue, greenValue, blueValue;

  // Map the position to RGB values
  if (position == 0)
  {
    redValue = 255;
    greenValue = 0;
    blueValue = 0;
  }
  else if (position == 45)
  {
    redValue = 255;
    greenValue = 255;
    blueValue = 0;
  }
  else if (position == 90)
  {
    redValue = 0;
    greenValue = 255;
    blueValue = 0;
  }
  else if (position == 135) 
  {
    redValue = 0;
    greenValue = 255;
    blueValue = 255;
  }
  else if (position == 180)
  {
    redValue = 255;
    greenValue = 0;
    blueValue = 255;
  }

  // Set RGB LED colors
  analogWrite(rgbRed, redValue);
  analogWrite(rgbGreen, greenValue);
  analogWrite(rgbBlue, blueValue);
}

void transitionColors()
{
  int delayTime = 50; // Delay time between steps

  if (newPosition == 0)
  {
    for (int i = 180; i >= 0; i -= 45)
  	{
      moveServo(i);
      delay(delayTime);
    }
   return;
  }
  if (newPosition == 180)
  {
    for (int i = 0; i <= 180; i += 45)
  	{
      moveServo(i);
      delay(delayTime);
    }
    return;
  }
}
