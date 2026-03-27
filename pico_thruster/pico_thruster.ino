#include <Servo.h>

Servo thruster;
const int thrusterPin = 15; // GP15 (Physical Pin 20)

void setup() {
  Serial.begin(115200);
  
  // Attach the thruster and set the signal range
  thruster.attach(thrusterPin, 1100, 1900);

  // Arming sequence
  Serial.println("Arming ESC (1500us)... Please wait.");
  thruster.writeMicroseconds(1500); 
  delay(5000); 
  Serial.println("--- System Armed ---");
  Serial.println("Enter a PWM value between 1100 and 1900:");
}

void loop() {
  if (Serial.available() > 0) {
    // Read the incoming integer
    int pwmValue = Serial.parseInt();
    
    // Validate and update if it's within range
    if (pwmValue >= 1100 && pwmValue <= 1900) {
      Serial.print("Setting PWM to: ");
      Serial.println(pwmValue);
      thruster.writeMicroseconds(pwmValue);
    } else if (pwmValue != 0) {
      Serial.println("Error: Value out of range (1100-1900).");
    }
    
    // Clear the buffer
    while(Serial.available() > 0) Serial.read();
  }
}
