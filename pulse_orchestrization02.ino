#include <Servo.h>

#define interrupt_pin 15
#define pulse_out 16
#define pot_in A0
#define servo_pin 0

Servo servo;

bool pulse_received = false;
int pulse_time = 10;
int pulse_start_time = 0;
bool pulse_started = false;

int delay_time = 1000;
int servo_time = 40;
bool servo_started = false;
int last_pulse = 0;
int last_move = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(pulse_out, OUTPUT);
  //pinMode(servo_pin, OUTPUT);
  pinMode(pot_in, INPUT);
  pinMode(interrupt_pin, INPUT_PULLUP);
  attachInterrupt(interrupt_pin, on_pulse, FALLING);
  servo.attach(servo_pin, 500, 2450);
  Serial.begin();
}

void loop() {
  int value = analogRead(pot_in);
  delay_time = map(value, 0, 1023, 100, 2000);
  if (pulse_received) {
    digitalWrite(LED_BUILTIN, HIGH);
    if (!servo_started) {
      servo_started = true;
      servo.write(90);
      last_move = millis();
    }
    if (millis() - last_pulse > delay_time) {
      send_pulse();
    }
  }
  if (millis() - last_move > servo_time) {
    servo.write(70);
  }
}

void send_pulse() {
  if (pulse_started) {
    if (millis() - pulse_start_time > pulse_time) {
      digitalWrite(pulse_out, HIGH);
      digitalWrite(LED_BUILTIN, LOW);
      pulse_started = false;
      pulse_received = false;
    }
  }
  else {
    pulse_started = true;
    digitalWrite(pulse_out, LOW);
    pulse_start_time = millis();
  }
}

void on_pulse() {
  if (!pulse_received) {
    pulse_received = true;
    servo_started = false;
    last_pulse = millis();
  }
}