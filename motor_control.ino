// The Relay Module represents my DC Motor. The function of this project is to 
// implement a low-voltage safety control switch for a high-power electromechanical 
// actuator. By utilizing an embedded microcontroller (Arduino Uno), the software 
// isolates the manual user input (a push-button configured with an internal pull-up 
// resistor) from the primary load driving mechanism. When the user depresses the 
// button, the software detects a transition to a LOW logic state and energises the 
// relay circuit, safely bridging power to the custom-built DC motor without exposing 
// the low-power logic pins to inductive voltage spikes or excessive current draw.


const int motorPin = 8;
const int buttonPin = 2;

void setup() {

  pinMode(motorPin, OUTPUT); 
  pinMode(buttonPin, INPUT_PULLUP); // Pin remains at 5V (HIGH) until button pulls to LOW
  digitalWrite(motorPin, LOW); // DC motor starts in OFF state
}

void loop() {

  int buttonState = digitalRead(buttonPin);

  if(buttonState == LOW) { // If button is pressed == LOW
    digitalWrite(motorPin, HIGH); // Turn motor on
  }
  else {
    digitalWrite(motorPin, LOW); // Turn motor off
  }

}
