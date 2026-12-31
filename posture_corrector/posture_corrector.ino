#include <avr/power.h>
#include <avr/sleep.h>

const int vibrator = 2;
const int flex_sensor_1 = A2; // Analog pin
const int button = 3;

const int badPostureLow = 875;
const int badPostureHigh = 895;

void setup() {
  pinMode(vibrator, OUTPUT);
  pinMode(flex_sensor_1, INPUT);
  pinMode(button, INPUT_PULLUP);

  for (int i = 9; i <= 11; i++) {
    pinMode(i, OUTPUT);
    digitalWrite(i, LOW);
  }

  for (int i = A3; i <= A5; i++) {
    pinMode(i, OUTPUT);
    digitalWrite(i, LOW);
  }

  Serial.begin(9600);

  power_timer1_disable();
  power_timer2_disable();
}

void loop() {
  Serial.print("Button: ");
  Serial.print(digitalRead(button));
  Serial.println();

  if (digitalRead(button) == HIGH) {

    int sensorValue = getSensorAverage();
    Serial.print("Sensor value: ");
    Serial.println(sensorValue);

    // If posture is bad, buzz – check the sensor values
    if (sensorValue < badPostureLow || sensorValue > badPostureHigh) {
      digitalWrite(vibrator, HIGH); // If posture is bad, buzz – check the sensor
      delay(1000); // Give time to adjust
      digitalWrite(vibrator, LOW); //turn the vibrator off
    }
  }
  else {
    digitalWrite(vibrator, LOW); //incase
    goToIdleSleep();
  }
}

int getSensorAverage() {
  long sum = 0;
  int samplesNumber = 10;
  for (int i = 0; i < samplesNumber; i++) {
    sum += analogRead(flex_sensor_1);
    delay(50);
  }
  return sum / samplesNumber;
}

void goToIdleSleep() {
  set_sleep_mode(SLEEP_MODE_IDLE);
  sleep_enable();
  sleep_cpu();
  sleep_disable();
}
