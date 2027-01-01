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
const int offsetB = -1;

Motor motor1(AIN1, AIN2, PWMA, offsetA, STBY);
Motor motor2(BIN1, BIN2, PWMB, offsetB, STBY);
int speed = 120;
void setup(){
    delay(3000);
}

void loop(){
    motor1.drive(speed, 1000);
    delay(100);
    motor1.drive(-1*speed, 1000);
    delay(100);
    motor1.brake();

    motor2.drive(speed, 1000);
    delay(100);
    motor2.drive(-1*speed, 1000);
    delay(100);
    motor2.brake();

    delay(1000);
    forward(motor1, motor2, speed);
    delay(1000);
    left(motor1, motor2, speed);
    delay(1000);
    right(motor1, motor2, speed);
    delay(1000);
    back(motor1, motor2, speed);
    delay(1000);
    brake(motor1, motor2);
    delay(100);

}