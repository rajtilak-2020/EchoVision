// HC-SR04 Single Sensor Test Code for Arduino
// Test floor hazard detection logic with Serial Monitor
// Upload to Arduino Uno, open Serial Monitor (9600 baud)

// Pin definitions
const int trigPin = 2;
const int echoPin = 3;
const long minDist = 20;   // cm - ignore too close (legs)
const long maxDist = 150;  // cm - ignore too far
const long dropThreshold = 120; // cm - sudden drop alert
const long normalGround = 80;   // cm - expected ground distance

long duration;
long distance;
long prevDistance = 0;
int dropCounter = 0;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("=== Floor Hazard Sensor Test ===");
  Serial.println("Point sensor down, test with hand/objects");
  Serial.println("Distance (cm) | Status | Alert");
  Serial.println("-----------------------------------");
}

void loop() {
  // Trigger ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read echo
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // Speed of sound calculation
  
  // Filter invalid readings
  if (distance < minDist || distance > maxDist) {
    Serial.print("IGNORED: ");
    Serial.println(distance);
    delay(200);
    return;
  }
  
  // Stair/pothole detection logic
  String status = "CLEAR";
  if (distance > dropThreshold && prevDistance > 0 && prevDistance < normalGround) {
    dropCounter++;
    if (dropCounter >= 3) {
      status = "🚨 POTHOLE/DROP DETECTED";
    } else {
      status = "⚠️  Possible drop (" + String(dropCounter) + "/3)";
    }
  } else {
    dropCounter = 0;
    if (distance > 90) {
      status = "📉 Low ground - CAUTION";
    }
  }
  
  // Output to Serial Monitor
  Serial.print(distance);
  Serial.print(" cm | ");
  Serial.print(status);
  Serial.print(" | Prev: ");
  Serial.println(prevDistance);
  
  prevDistance = distance;
  delay(300); // Reading interval
}
