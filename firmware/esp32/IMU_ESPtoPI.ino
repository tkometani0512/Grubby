
#include <Wire.h>
#include <Adafruit_ICM20948.h>
#include <Adafruit_Sensor.h>

// IMU I2C connections
#define SDA_PIN 4
#define SCL_PIN 5

// UART connections to Raspberry Pi
#define ESP_TX 44
#define ESP_RX 1

#define BAUD_RATE 115200
#define SAMPLE_INTERVAL 20  // 50 Hz

Adafruit_ICM20948 imu;

// Use UART1 for Pi communication
HardwareSerial PiSerial(1);

unsigned long lastSample = 0;
uint32_t sequence = 0;

void setup() {
  // USB Serial Monitor
  Serial.begin(115200);
  delay(2000);

  Serial.println("Starting ESP32 IMU UART system");

  // UART for Raspberry Pi
  // Arguments: baud, format, RX pin, TX pin
  PiSerial.begin(
    BAUD_RATE,
    SERIAL_8N1,
    ESP_RX,
    ESP_TX
  );

  // I2C initialization
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  // Detect IMU
  bool connected = imu.begin_I2C(0x68, &Wire);

  if (!connected) {
    connected = imu.begin_I2C(0x69, &Wire);
  }

  if (!connected) {
    Serial.println("ERROR: IMU not detected!");
    while (true) {
      delay(1000);
    }
  }

  Serial.println("IMU connected!");

  imu.setAccelRange(ICM20948_ACCEL_RANGE_4_G);
  imu.setGyroRange(ICM20948_GYRO_RANGE_500_DPS);

  Serial.println("Sending data to Raspberry Pi...");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSample < SAMPLE_INTERVAL) {
    return;
  }

  lastSample = now;

  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;
  sensors_event_t mag;

  bool success = imu.getEvent(
    &accel, &gyro, &temp, &mag
  );

  if (!success) {
    Serial.println("IMU read failed");
    return;
  }

  // Convert sensor values into JSON
  char message[256];

  snprintf(
    message,
    sizeof(message),
    "{\"seq\":%lu,\"time\":%lu,"
    "\"ax\":%.3f,\"ay\":%.3f,\"az\":%.3f,"
    "\"gx\":%.4f,\"gy\":%.4f,\"gz\":%.4f,"
    "\"mx\":%.2f,\"my\":%.2f,\"mz\":%.2f,"
    "\"temp\":%.2f}",
    (unsigned long)sequence++,
    now,
    accel.acceleration.x,
    accel.acceleration.y,
    accel.acceleration.z,
    gyro.gyro.x,
    gyro.gyro.y,
    gyro.gyro.z,
    mag.magnetic.x,
    mag.magnetic.y,
    mag.magnetic.z,
    temp.temperature
  );

  // Send to Raspberry Pi over UART
  PiSerial.println(message);

  // Show on laptop over USB
  Serial.println(message);
}
