/*
 * IR Sensor Security Alarm
 * IR Out -> Pin 2
 * Buzzer (+) -> Pin 13
 * Buzzer (-) -> GND
 */

const int irPin = 2;       // IR sensor output
const int buzzerPin = 13;  // Buzzer positive leg
const int detectionDelay = 200; // How long to keep buzzer on (milliseconds)

void setup() {
  pinMode(irPin, INPUT);      
  pinMode(buzzerPin, OUTPUT); 
  
  // Start Serial at 9600 baud
  Serial.begin(9600);
  
  // Quick beep to show the system is starting up
  digitalWrite(buzzerPin, HIGH);
  delay(100);
  digitalWrite(buzzerPin, LOW);
  
  Serial.println("System Ready: Monitoring for objects...");
}

void loop() {
  // Read the sensor (LOW = Object detected, HIGH = Clear)
  int sensorValue = digitalRead(irPin);

  if (sensorValue == LOW) {
    // Action when object is detected
    digitalWrite(buzzerPin, HIGH); 
    Serial.println("ALARM: Object Detected!");
    
    // Keep buzzer on for a moment so it's not a tiny "click"
    delay(detectionDelay); 
  } else {
    // Action when nothing is detected
    digitalWrite(buzzerPin, LOW);  
  }
  
  // Small stability delay
  delay(10); 
}