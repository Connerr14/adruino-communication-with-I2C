/*
Created By Conner Recoskie
Date: Nov, 23rd, 2023
Description: Two arduinos communicating.
The first arduino gets the button press, then sends the data to the
second arduino. The second ardiuno carries out the motor movement
and light changes.
*/


//Sender
// Wire Master Writer
// by Nicholas Zambetti <http://www.zambetti.com>

// Demonstrates use of the Wire library
// Writes data to an I2C/TWI Peripheral device
// Refer to the "Wire Peripheral Receiver" example for use with this

// Created 29 March 2006

// This example code is in the public domain.


#include <Servo.h>
Servo myservo;

#include <Wire.h>
int button1 = 2;
int button2 = 3;


void setup()
{
  myservo.attach(4);        	// Attach servo to pin 4
  Wire.begin(4);            	// join i2c bus with address #4
  Serial.begin(9600);   // start serial for output
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);
}

void loop()
{
  if (digitalRead(button1) == HIGH) 
  {
    Wire.beginTransmission(4); // transmit to device #4
    Wire.write(1);           // sends '1' to the Peripheral Receiver Arduino
    Wire.endTransmission();    // stop transmitting
    delay(500);                // Debounce delay
  }

  if (digitalRead(button2) == HIGH) 
  {
    Wire.beginTransmission(4); // transmit to device #4
    Wire.write(2);           // sends '2' to the Peripheral Receiver Arduino
    Wire.endTransmission();    // stop transmitting
    delay(500);                // Debounce delay
  }
}





