#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(A1, A0);

#define ENA 3
#define IN1 7
#define IN2 8
#define IN3 5
#define IN4 4
#define ENB 6
#define SPEED 150

const int led    = 9;    // moved to a digital pin (A6 can't output)
const int buzzer = 10;
const int trig   = A4;
const int echo   = A5;
const int flame  = 2;

const byte address[6] = "00002";

char command = 'S';
unsigned long lastPacket = 0;

void drive(bool l1, bool l2, bool r1, bool r2, int spd) {
  digitalWrite(IN1, l1); digitalWrite(IN2, l2);
  digitalWrite(IN3, r1); digitalWrite(IN4, r2);
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);
}

void forword()  { drive(1, 0, 1, 0, SPEED); }
void backword() { drive(0, 1, 0, 1, SPEED); }
void left()     { drive(0, 0, 1, 0, SPEED); }
void right()    { drive(1, 0, 0, 0, SPEED); }
void stopp()    { drive(0, 0, 0, 0, 0); }

long readDistanceCm() {
  digitalWrite(trig, LOW);  delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 25000);   // 25 ms timeout
  if (duration == 0) return 999;                // no echo = nothing close
  return duration * 0.0343 / 2;
}

void checkFlame() {
  digitalWrite(buzzer, digitalRead(flame) == LOW);  // LOW = fire detected
}

void setup() {
  Serial.begin(9600);

  radio.begin();
  radio.setChannel(100);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.openReadingPipe(1, address);
  radio.startListening();

  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(flame, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);

  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopp();
}

void loop() {
  checkFlame();

  // 1) Obstacle has priority over the remote
  long distance = readDistanceCm();
  if (distance <= 20) {
    digitalWrite(led, HIGH);
    backword();
    delay(200);
    stopp();
    command = 'S';
    return;
  }
  digitalWrite(led, LOW);

  // 2) Otherwise obey the remote
  if (radio.available()) {
    radio.read(&command, sizeof(command));
    lastPacket = millis();
    Serial.println(command);
  }

  // 3) Failsafe: stop if no signal for 500 ms
  if (millis() - lastPacket > 500) command = 'S';

  switch (command) {
    case 'F': forword();  break;
    case 'B': backword(); break;
    case 'L': left();     break;
    case 'R': right();    break;
    default:  stopp();    break;
  }
}
