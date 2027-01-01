#include <Arduino.h>

// My MS90S Servo Demo

const int servoPin = 17;

float angle_to_ms(float angle){
    return 1.55 - angle/90*0.95;
}
int ms_to_pwm(float ms){
    return ms / 20 * 16384;
}
int angle_to_pwm(int angle){
    return ms_to_pwm(angle_to_ms(angle));
}
void setup(){
    analogWrite(servoPin, 0); // init pwm for that pin
    analogWriteResolution(servoPin, 14);
    analogWriteFrequency(servoPin, 50);
    analogWrite(servoPin, angle_to_pwm(0));
    delay(2000);
}

void moveSlowly(int start, int end){
    if (start < end){
        for (int i = start+1; i <= end; i++){
            analogWrite(servoPin, angle_to_pwm(i));
            delay(10);
        }
    }else{
        for (int i = start-1; i >= end; i--){
            analogWrite(servoPin, angle_to_pwm(i));
            delay(10);
        }
    }
}
void loop(){
    analogWrite(servoPin, angle_to_pwm(0));
    delay(2000);
    analogWrite(servoPin, angle_to_pwm(90));
    delay(2000);
    analogWrite(servoPin, angle_to_pwm(0));
    delay(2000);
    analogWrite(servoPin, angle_to_pwm(-90));
    delay(2000);
    analogWrite(servoPin, angle_to_pwm(0));
    delay(2000);
    moveSlowly(0, 90);
    delay(2000);
    moveSlowly(90, 0);
    delay(2000);
    moveSlowly(0, -90);
    delay(2000);
    moveSlowly(-90, 0);
    delay(2000);
}