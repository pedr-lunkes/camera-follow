#include <ESP32Servo.h>

const int servo1Pin = 13;
const int servo2Pin = 14;

Servo servo1;
Servo servo2;


void setup(){
  Serial.begin(115200);
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);
}

void loop(){
  if(Serial.available() > 0){
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    int servoPos[2];
    int count = 0;
    int lastSpace = -1;

    for (int i = 0; i <= cmd.length() && count < 2; i++) {
      if (cmd.charAt(i) == ' ' || i == cmd.length()) {
        String sub = cmd.substring(lastSpace + 1, i);
        sub.trim();

        if (sub.length() > 0) {
          int pos = sub.toInt();
          servoPos[count++] = pos;
        }
        lastSpace = i;
      }
    }

    if(count == 2){
      servo1.write(servoPos[0]);
      servo2.write(servoPos[1]);
    }
  }

  delay(10);
}
