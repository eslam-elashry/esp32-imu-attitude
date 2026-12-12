/*
  IMU attitude estimation with a complementary filter.
  ESP32 + MPU6050, simulating a small attitude sensor board.

  The gyro is smooth but drifts. The accelerometer does not drift but is
  noisy and only works when the board is close to level. The complementary
  filter takes the gyro for the short term and the accelerometer for the
  long term.
*/
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

const float ALPHA = 0.98;      // gyro weight. Higher = smoother, slower to correct

float roll = 0.0;
float pitch = 0.0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);          // ESP32 default I2C: SDA=21, SCL=22

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found");
    while (1) delay(10);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("roll,pitch");   // header for the Serial Plotter
  lastTime = millis();
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;
  if (dt <= 0) return;

  // --- Angle from the accelerometer: where gravity points
  float rollAcc = atan2(a.acceleration.y, a.acceleration.z) * 180.0 / PI;
  float pitchAcc = atan2(-a.acceleration.x,
                         sqrt(a.acceleration.y * a.acceleration.y +
                              a.acceleration.z * a.acceleration.z)) * 180.0 / PI;

  // --- Complementary filter: integrate the gyro, then pull slowly toward the accelerometer
  roll  = ALPHA * (roll  + (g.gyro.x * 180.0 / PI) * dt) + (1.0 - ALPHA) * rollAcc;
  pitch = ALPHA * (pitch + (g.gyro.y * 180.0 / PI) * dt) + (1.0 - ALPHA) * pitchAcc;

  Serial.print(roll, 2);
  Serial.print(",");
  Serial.println(pitch, 2);

  delay(20);   // 50 Hz
}
