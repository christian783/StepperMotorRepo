#include <Stepper.h>
// Define steps per revolution for 28BYJ-48 motor
const int STEPS_PER_REV = 2048;
// Initialize the stepper library on pins connected to ULN2003 driver
Stepper myStepper(STEPS_PER_REV, 8, 10, 9, 11);
void setup() {
  Serial.begin(9600);
  Serial.println("Stepper Motor Controller Ready");
  Serial.println("Enter command: rotate <degrees>");
  myStepper.setSpeed(10); // RPM (adjust speed as needed)
}
void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim(); // remove spaces/newlines
    if (input.startsWith("rotate")) {
      int spaceIndex = input.indexOf(' ');
      if (spaceIndex > 0) {
        int degrees = input.substring(spaceIndex + 1).toInt();
        long steps = (long)degrees * STEPS_PER_REV / 360;
        Serial.print("Rotating ");
        Serial.print(degrees);
        Serial.println(" degrees...");
        myStepper.step(steps);
        Serial.println("Done.");
      }
    } else {
      Serial.println("Invalid command. Use: rotate <degrees>");
    }
  }
}
