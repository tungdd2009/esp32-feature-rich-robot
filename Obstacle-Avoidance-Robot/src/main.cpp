#include <Arduino.h>
#include <SparkFun_TB6612.h>
// My Motor Demo

#define AIN1 4
#define AIN2 5
#define PWMA 6

#define BIN1 10
#define BIN2 11
#define PWMB 12

#define STBY 15

const int offsetA = 1;
const int offsetB = 1;

Motor motor1(AIN1, AIN2, PWMA, offsetA, STBY);
Motor motor2(BIN1, BIN2, PWMB, offsetB, STBY);
int speed = 255;
void setup(){

}

void loop(){

    motor1.drive(255, 1000);
    delay(100);
    motor1.brake();

    forward(motor1, motor2);
    back(motor1, motor2, speed);
    left(motor1, motor2, speed);
    right(motor1, motor2, speed);

    motor1.drive(255, 1000);
    motor2.drive(255, 1000);
    motor1.drive(-255, 1000);
    motor2.drive(-255, 1000);
    brake(motor1, motor2);
}