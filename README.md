# Smart Posture Corrector

A wearable back brace that detects slouching with a flex sensor and buzzes to remind you to sit up straight. It runs on a LilyPad Arduino USB and was built as a group project.

![Front and back of the wearable, with components labelled](images/wearable.png)

## How it works

![Block diagram: flex sensor, button and battery feed the LilyPad, which drives the vibration motor](images/block-diagram.png)

1. A flex sensor along the spine bends with the wearer's back.
2. The LilyPad averages 10 sensor readings, taken 50 ms apart, to smooth out noise.
3. If the average is outside the good-posture range (875 to 895), the vibration motor buzzes for 1 second.
4. When the button is switched off, the motor stays off and the LilyPad goes into idle sleep between checks.

A foam fulcrum under the sensor exaggerates the bend. With one test user, it raised the difference between upright and slouched readings from about 5 to 18–23.

## Hardware

- LilyPad Arduino USB
- 4-inch flex sensor and a resistor (voltage divider)
- Coin vibration motor
- ON/OFF button
- 3.7 V LiPo battery (JST-PH connector)
- Elastic back brace, conductive thread, fabric and EVA foam enclosure, foam fulcrum (5.5 cm high)

| Component | LilyPad pin |
| --- | --- |
| Vibration motor | 2 |
| ON/OFF button | 3 |
| Flex sensor | A2 |

The circuit below is modelled in Tinkercad with an Arduino Uno, using the same pins as the LilyPad.

![Tinkercad circuit diagram](images/circuit-diagram.png)

## Running the code

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Open `posture_corrector/posture_corrector.ino`.
3. Connect the LilyPad by USB and select **LilyPad Arduino USB** as the board, then select its port.
4. Click **Upload**.
5. Open the Serial Monitor at 9600 baud to see the button state and sensor values.

### Calibrating

Readings vary with the wearer, brace fit and resistor. Note your readings while upright and while slouching, then change `badPostureLow` and `badPostureHigh` at the top of the sketch.

## Limitations and future work

- **Fixed threshold:** there is no per-user calibration yet.
- **Short sensor:** a 4-inch sensor does not cover the whole thoracic spine. A longer sensor or an IMU would be more precise.
- **Vibration strength:** the motor can be hard to feel through thick clothing.
- **No wireless:** Bluetooth and a mobile app could add posture tracking and phone alerts.

## About

This was a group project by a team of five, covering sensors, haptic feedback, embedded software, power and electronics, and mechanical design.
