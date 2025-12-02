#include <Servo.h>
#include <SoftwareSerial.h>

#define TRIG 8
#define ECHO 9
#define SERVO_PIN 3
#define RED_PIN 19
#define GREEN_PIN 20
#define BLUE_PIN 21

SoftwareSerial BT(53, 50);   // HC-05 TX→D53, RX→D50
Servo servo;

long duration;
int distance;
bool isOpen = false;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  servo.attach(SERVO_PIN);
  servo.write(0);
  setColor(255, 0, 0);

  Serial.println("Bluetooth Trashcan Ready");
}

void loop() {
  checkBluetooth();
  checkUltrasonic();
  delay(200);
}

void checkBluetooth() {
  if (BT.available()) {
    String cmd = BT.readStringUntil('\n');
    cmd.trim();
    Serial.print("Received: ");
    Serial.println(cmd);

    if (cmd.equalsIgnoreCase("open")) {
      openLid();
    }
  }
}

void checkUltrasonic() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);
  distance = duration * 0.034 / 2;

  if (distance > 0 && distance < 20 && !isOpen) {
    openLid();
  }
}

void openLid() {
  servo.write(100);
  isOpen = true;
  setColor(0, 255, 0);
  Serial.println("OPEN");
  BT.println("OPEN");
  delay(3000);
  closeLid();
}

void closeLid() {
  servo.write(0);
  isOpen = false;
  setColor(255, 0, 0);
  Serial.println("CLOSE");
  BT.println("CLOSE");
}

void setColor(int r, int g, int b) {
  analogWrite(RED_PIN, 255 - r);
  analogWrite(GREEN_PIN, 255 - g);
  analogWrite(BLUE_PIN, 255 - b);
}
