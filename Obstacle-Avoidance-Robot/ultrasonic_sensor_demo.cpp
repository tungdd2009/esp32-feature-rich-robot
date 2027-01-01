#include <Arduino.h>
// HC SR04 Ultrasonic sensor demo

const int trigPin = 32;
const int echoPin = 33;
const float speed_of_sound = 0.034; // cm/s
long duration;
int distance;
const int greenPin = 27;
const int redPin = 26;
void setup() {
  Serial.begin(115200);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(redPin, OUTPUT);
}

void loop() {
  // important part
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * speed_of_sound / 2;
  // end of important part
  Serial.println("Distance: " + String(distance) + " cm");
  if (distance > 10){
    digitalWrite(greenPin, HIGH);
    digitalWrite(redPin, LOW);
  }else if (distance > 0){
    digitalWrite(greenPin, LOW);
    digitalWrite(redPin, HIGH);
  }
  delay(100);
}

