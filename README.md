# 🗑️ Smart Trash Bin (Ultrasonic + Bluetooth Control)

초음파 센서를 이용해 **손이 가까워지면 자동으로 뚜껑이 열리고**,  
HC-05 블루투스 모듈로 스마트폰에서 `"open"` 명령을 보내도 뚜껑이 열리는  
아두이노 기반 스마트 쓰레기통 프로젝트입니다.

---

## 📌 기능 요약
- 손이 20cm 이내로 접근하면 자동 개폐
- 스마트폰 Bluetooth Terminal 앱에서 `"open"` 입력 시 수동 개폐 가능
- 뚜껑 자동 닫힘(3초 후)
- RGB LED 색상으로 상태 표시  
  - 🔴 빨강: 닫힘  
  - 🟢 초록: 열림  

---

## ⚙️ 사용한 하드웨어
| 부품 | 설명 |
|------|------|
| Arduino Mega | 메인 MCU |
| HC-SR04 | 초음파 거리 센서 |
| SG90 / MG996R Servo | 뚜껑 개폐용 모터 |
| HC-05 Bluetooth | 무선 제어 |
| RGB LED | 상태 표시 |
| 브레드보드 / 점퍼 케이블 | 회로 연결 |

---

## 📐 시스템 동작 흐름
1. 초음파 센서가 거리를 측정  
2. 20cm 이하 접근 시 자동으로 뚜껑 열림  
3. Bluetooth 앱에서 `"open"` 입력 시 원격 개방  
4. RGB LED 색 변경 (닫힘=빨강 / 열림=초록)  
5. 3초 후 자동 닫힘  

---

## 🧠 코드 구조 요약
setup()
├─ 블루투스 초기화
├─ 초음파 센서 핀 설정
├─ 서보 초기 위치(0°)
└─ LED 초기 색상(빨강)

loop()
├─ checkBluetooth() → 스마트폰 명령 감지
└─ checkUltrasonic() → 20cm 이내 접근 감지

openLid()
├─ 서보 100°
├─ LED 초록
├─ OPEN 전송
└─ 3초 후 closeLid()

closeLid()
├─ 서보 0°
├─ LED 빨강
└─ CLOSE 전송

yaml
코드 복사

---

## 📱 Bluetooth 제어 예시
open
OPEN
CLOSE

arduino
코드 복사

---

## 🧩 주요 코드
```cpp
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
📄 라이센스
MIT License

✨ 제작자
IoT 기반 스마트 시스템 개발

Bluetooth + 센서 통합 기능 구현

yaml
코드 복사
