# ESP32 IMU Attitude Estimation

Roll and pitch estimation on an ESP32 with an MPU6050, using a complementary
filter. Runs in [Wokwi](https://wokwi.com) in the browser, no hardware needed.

## Output

![Wokwi serial plotter: roll and pitch converging after the board is tilted](serial-plotter.png)

Board tilted 25° about X and 10° about Y: roll settles at 30.6° and pitch at 12.3° as the complementary filter converges.

## Why a complementary filter

A gyroscope is smooth and fast but drifts: integrate it for a minute and the
angle walks away. An accelerometer does not drift, because gravity gives it an
absolute reference, but it is noisy and only tells you the truth when the board
is close to level, since it measures gravity plus whatever linear acceleration
the board is under.

The complementary filter takes the gyro for the short term and the
accelerometer for the long term:

    angle = ALPHA * (angle + gyro * dt) + (1 - ALPHA) * angleFromAccelerometer

With `ALPHA = 0.98` the gyro carries most of each update and the accelerometer
pulls the estimate back toward gravity slowly. High `ALPHA` is smooth and slow
to correct. Low `ALPHA` is responsive and noisy.

## Wiring

| MPU6050 | ESP32 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## Running it

1. Open the project in Wokwi.
2. Add a `libraries.txt` tab containing:

       Adafruit MPU6050
       Adafruit Unified Sensor

3. Press play, then open the Serial Plotter to watch `roll,pitch` live.

## What to change to see it break

- `ALPHA = 0.0`: the estimate follows the accelerometer only. It jumps with
  every bit of noise and ignores the gyro completely.
- `ALPHA = 1.0`: it integrates the gyro only. Smooth, then it drifts.
- `ALPHA = 0.5`: the middle ground, and the one that shows why the filter
  exists at all.

## Background

Built as a follow-up to
[satellite-attitude-simulator](https://github.com/Soeslam/satellite-attitude-simulator),
which does the same job in Python with a star tracker instead of an
accelerometer. This version is the embedded side: a real IMU, a real I2C bus
and a real loop timing problem.
