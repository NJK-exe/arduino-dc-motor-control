# arduino-dc-motor-control
A low-voltage microcontroller safety switch for a custom DC motor using a relay module.


# Embedded Relay Controller for a Custom DC Motor
Institution: University of Pretoria  
Module: Electrical Engineering (EIR 211)  

An academic embedded engineering project bridging custom physical machine fabrication with software-isolated digital control loops.

## Interactive Logic Simulation
Before physical integration, the firmware control layout was fully mapped, wired, and simulated:
[Click here to run the live Wokwi Simulation](https://wokwi.com/projects/469196103890124801)

## Custom Motor Design and Verification

* [Click here to watch the Video Demonstration of the physical motor running](https://drive.google.com/file/d/1xlLECtbbCgTBjco1O1ntgVzY3py1U3ES/view?usp=sharing)

| Top-Down Machine Assembly |
| --- |
| <img src="Motor pic top down view.jpeg" width="360" alt="Top-down view of custom built DC motor"/> |

---  

## Project Context and Abstract
As part of the EIR 211 coursework, I co-designed and fabricated a rotational permanent magnet DC motor completely from scratch. This involved winding the rotor by hand and structuring the frame within a standard 2-litre plastic ice cream tub under a strict R200 cost cap. 

While the motor runs successfully under a direct hardware connection, drawing high current directly from low-power microcontroller logic pins poses an immediate risk of destroying sensitive integrated circuits. To solve this, this repository introduces a software-controlled relay system that creates a safe separation between circuits. The Arduino Uno functions as the digital controller. It monitors manual user inputs via a pull-up network and uses firmware logic to switch the high-power mechanical relay loop safely, protecting the processor from electrical damage.

---

### Machine Build Characteristics
* Control Unit: Arduino Uno (Atmega328P Microcontroller)
* Isolation Framework: 5V Electromagnetic Relay Module
* Input Interface: Manual Tactile Push-Button
* Stator Design: Permanent magnet configuration, utilizing stationary permanent magnets to establish the constant magnetic field.
* Rotor Assembly: Hand-wound dual-coil armature operating on the Lorentz force principle.
* Physical Assembly Cost: R189.80, which adheres to the strict sub-R200 academic constraint.

---

## Documentation and References
For a deep dive into the laboratory data or the project guidelines, please consult the documents stored directly in this repository:
* The project brief outlining construction and evaluation parameters can be found in the [EIR 211 Practical Guide](./EIR%20211%20Prac%203%20Guide%202026.pdf).
* The exact calculations and recorded measurements from the test session are detailed in the [Lab Measurement Information Sheet](./EIR21%20Prac%203%20Info%20Sheet.pdf).

---

## Control Firmware (C++)
The control loop relies on inverted input logic. The internal pull-up network maintains the input node at a steady 5V reference. Pressing the manual button pulls the digital node directly to ground (LOW), triggering the control loop to flip the relay driving pin.

```cpp
// The Relay Module isolates and protects the microcontroller from the DC Motor loop.
const int motorPin = 8;
const int buttonPin = 2;

void setup() {
  pinMode(motorPin, OUTPUT); 
  pinMode(buttonPin, INPUT_PULLUP); // Pin remains at 5V (HIGH) until button pulls to LOW
  digitalWrite(motorPin, LOW);      // DC motor starts in default OFF state
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  if(buttonState == LOW) {          // If manual button is pressed
    digitalWrite(motorPin, HIGH);   // Energize relay coil -> Motor runs
  } else {
    digitalWrite(motorPin, LOW);    // De-energize relay coil -> Motor stops
  }
}
