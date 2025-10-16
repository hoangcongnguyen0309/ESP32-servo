
#include <ESP32Servo.h>

// Khai báo 
Servo servoBase;
Servo servoShoulder;
Servo servoElbow;
Servo servoGripper;

// Chân GPIO 
const int pinBase     = 27;
const int pinShoulder = 26;
const int pinElbow    = 25;
const int pinGripper  = 33;

// Góc ban đầu
int angleBase     = 45;
int angleShoulder = 45;
int angleElbow    = 45;
int angleGripper  = 45;



void setup() {
  Serial.begin(115200);
  delay(2000);
  // Gắn chân GPIO
  servoBase.attach(pinBase);
  servoShoulder.attach(pinShoulder);
  servoElbow.attach(pinElbow);
  servoGripper.attach(pinGripper);

  // Đặt góc ban đầu
  servoBase.write(angleBase);
  servoShoulder.write(angleShoulder);
  servoElbow.write(angleElbow);
  servoGripper.write(angleGripper);

  Serial.println("Servos đã đặt góc ban đầu!");
  Serial.println("Nhập 4 góc (0-180) cho Base, Shoulder, Elbow, Gripper, cách nhau bằng dấu ','");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim(); // loại bỏ khoảng trắng

    // Tách chuỗi thành 4 góc
    int angles[4];
    int lastIndex = 0;
    int commaIndex = 0;
    bool valid = true;

    for (int i = 0; i < 4; i++) {
      commaIndex = input.indexOf(',', lastIndex);
      String temp;
      if (commaIndex == -1 && i < 3) {
        valid = false; // chưa đủ 4 số
        break;
      } 
      if (i == 3) temp = input.substring(lastIndex);
      else temp = input.substring(lastIndex, commaIndex);

      temp.trim();
      angles[i] = temp.toInt();
      // Test góc an toàn cho các Servo (có thể chỉnh lại thông số sau)
      if (angles[0] < 10) angles[0] = 10;
      if (angles[0] > 170) angles[0] = 170;
      if (angles[1] < 20) angles[1] = 20;
      if (angles[1] > 120) angles[1] = 120;
      if (angles[2] < 20 ) angles[2] = 20;
      if (angles[2] > 120) angles[2] = 120;
      if (angles[3] < 15) angles[3] = 15;
      if (angles[3] > 70) angles[3] = 70;

      lastIndex = commaIndex + 1;
    }

    if (valid == false) {
      Serial.println("Nhập đúng 4 số từ 0-180, cách nhau bằng ','");
      return;
    }

    // Ghi góc vào servo
    angleBase     = angles[0]; servoBase.write(angleBase);
    angleShoulder = angles[1]; servoShoulder.write(angleShoulder);
    angleElbow    = angles[2]; servoElbow.write(angleElbow);
    angleGripper  = angles[3]; servoGripper.write(angleGripper);

    Serial.print("Base -> "); Serial.println(angleBase);
    Serial.print("Shoulder -> "); Serial.println(angleShoulder);
    Serial.print("Elbow -> "); Serial.println(angleElbow);
    Serial.print("Gripper -> "); Serial.println(angleGripper);
    Serial.println("Nhập tiếp 4 góc mới nếu muốn thay đổi.");
  }
}