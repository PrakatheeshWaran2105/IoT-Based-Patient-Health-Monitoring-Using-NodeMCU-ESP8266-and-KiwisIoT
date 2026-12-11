
#include <ESP8266WiFi.h>
#include <Wire.h>
#include <DHT.h>
#include <KiwisIoT.h>
#include <math.h>

// -------- WiFi Configuration --------
const char* ssid = "wifiname";
const char* pass = "wifipassword";
const char* topic = "dash_ID";

// -------- KiwisIoT --------
KiwisIoT kiwisiot(ssid, pass, topic);

// -------- Sensor Pins --------
#define DHTPIN D4
#define DHTTYPE DHT11

#define PULSE_PIN A0
#define BUZZER_PIN D7

DHT dht(DHTPIN, DHTTYPE);

// -------- MPU6050 --------
#define MPU_ADDR 0x68

// -------- Alert Limits --------
const float TEMP_LIMIT = 38.0;
const int LOW_BPM_LIMIT = 50;
const int HIGH_BPM_LIMIT = 120;

// -------- Sensor Values --------
float temperature = NAN;
float humidity = NAN;
float movementIntensity = 0;

int heartRate = 0;
int alertStatus = 0;

// -------- Timers --------
unsigned long lastPulseSample = 0;
unsigned long lastBeatTime = 0;
unsigned long lastDHTRead = 0;
unsigned long lastMPURead = 0;
unsigned long lastSendTime = 0;
unsigned long lastDisplayTime = 0;

// -------- Pulse Variables --------
float pulseBaseline = 512;
float pulseFiltered = 0;
float pulseEnvelope = 10;

float previousPulse = 0;
float pulseThreshold = 8;

bool pulseInitialized = false;

int bpmSamples[5] = {0, 0, 0, 0, 0};
int bpmIndex = 0;
int bpmCount = 0;

// -------- Pulse Sensor Reading --------
void readPulseSensor() {

  unsigned long now = millis();

  // Sample every 5 milliseconds
  if (now - lastPulseSample < 5) {
    return;
  }

  lastPulseSample = now;

  int rawValue = analogRead(PULSE_PIN);

  if (!pulseInitialized) {
    pulseBaseline = rawValue;
    previousPulse = 0;
    pulseInitialized = true;
    return;
  }

  // Remove DC baseline
  pulseBaseline += (rawValue - pulseBaseline) * 0.01;

  float pulseAC = rawValue - pulseBaseline;

  // Smooth pulse signal
  pulseFiltered =
      (0.70 * pulseFiltered) + (0.30 * pulseAC);

  // Track signal strength
  if (pulseFiltered > pulseEnvelope) {
    pulseEnvelope = pulseFiltered;
  } else {
    pulseEnvelope *= 0.995;
  }

  if (pulseEnvelope < 5) {
    pulseEnvelope = 5;
  }

  // Adaptive threshold
  pulseThreshold = pulseEnvelope * 0.45;

  if (pulseThreshold < 8) {
    pulseThreshold = 8;
  }

  if (pulseThreshold > 60) {
    pulseThreshold = 60;
  }

  // Detect rising pulse edge
  bool risingPulse =
      (pulseFiltered > pulseThreshold &&
       previousPulse <= pulseThreshold);

  if (risingPulse && now - lastBeatTime > 300) {

    if (lastBeatTime > 0) {

      unsigned long interval = now - lastBeatTime;

      int calculatedBPM = 60000 / interval;

      // Accept reasonable pulse intervals
      if (calculatedBPM >= 40 &&
          calculatedBPM <= 180) {

        bpmSamples[bpmIndex] = calculatedBPM;

        bpmIndex = (bpmIndex + 1) % 5;

        if (bpmCount < 5) {
          bpmCount++;
        }

        // Average BPM samples
        int total = 0;

        for (int i = 0; i < bpmCount; i++) {
          total += bpmSamples[i];
        }

        heartRate = total / bpmCount;
      }
    }

    lastBeatTime = now;
  }

  previousPulse = pulseFiltered;

  // Clear BPM if no recent pulse
  if (lastBeatTime > 0 &&
      now - lastBeatTime > 5000) {

    heartRate = 0;
    bpmCount = 0;
    bpmIndex = 0;
  }
}

// -------- DHT11 Reading --------
void readDHT11() {

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t)) {
    temperature = t;
  }

  if (!isnan(h)) {
    humidity = h;
  }
}

// -------- MPU6050 Initialization --------
bool initializeMPU() {

  Wire.beginTransmission(MPU_ADDR);

  Wire.write(0x6B);
  Wire.write(0);

  return Wire.endTransmission() == 0;
}

// -------- MPU6050 Reading --------
void readMPU6050() {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return;
  }

  Wire.requestFrom(MPU_ADDR, 6);

  if (Wire.available() < 6) {
    return;
  }

  int16_t ax =
      (int16_t)((Wire.read() << 8) | Wire.read());

  int16_t ay =
      (int16_t)((Wire.read() << 8) | Wire.read());

  int16_t az =
      (int16_t)((Wire.read() << 8) | Wire.read());

  float x = ax / 16384.0;
  float y = ay / 16384.0;
  float z = az / 16384.0;

  float magnitude = sqrt(x*x + y*y + z*z);

  movementIntensity = fabs(magnitude - 1.0);

  if (movementIntensity < 0.05) {
    movementIntensity = 0;
  }
}

// -------- Alert Checking --------
void checkAlerts() {

  alertStatus = 0;

  if (!isnan(temperature) &&
      temperature > TEMP_LIMIT) {
    alertStatus = 1;
  }

  if (heartRate > 0 &&
      (heartRate < LOW_BPM_LIMIT ||
       heartRate > HIGH_BPM_LIMIT)) {
    alertStatus = 1;
  }

  digitalWrite(
    BUZZER_PIN,
    alertStatus ? HIGH : LOW
  );
}

// -------- Send Data to KiwisIoT --------
void sendToKiwisIoT() {

  // Always send all channels
  kiwisiot.send("0", heartRate);
  kiwisiot.send("1", isnan(temperature) ? 0 : temperature);
  kiwisiot.send("2", isnan(humidity) ? 0 : humidity);
  kiwisiot.send("3", movementIntensity);
  kiwisiot.send("4", alertStatus);

  Serial.println();
  Serial.println("[TX] KiwisIoT Data:");

  Serial.print("BPM: ");
  Serial.println(heartRate);

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Movement: ");
  Serial.println(movementIntensity);

  Serial.print("Alert: ");
  Serial.println(alertStatus);
}

// -------- Display Data --------
void displayData() {

  Serial.println();
  Serial.println("===== PATIENT HEALTH MONITOR =====");

  Serial.print("Heart Rate: ");

  if (heartRate > 0) {
    Serial.print(heartRate);
    Serial.println(" BPM");
  } else {
    Serial.println("Waiting for pulse...");
  }

  Serial.print("Temperature: ");

  if (!isnan(temperature)) {
    Serial.print(temperature);
    Serial.println(" C");
  } else {
    Serial.println("DHT11 Error");
  }

  Serial.print("Humidity: ");

  if (!isnan(humidity)) {
    Serial.print(humidity);
    Serial.println(" %");
  } else {
    Serial.println("DHT11 Error");
  }

  Serial.print("Movement Intensity: ");
  Serial.println(movementIntensity, 3);

  Serial.print("Alert Status: ");
  Serial.println(alertStatus ? "WARNING" : "NORMAL");

  Serial.println("==================================");
}

// -------- Setup --------
void setup() {

  Serial.begin(115200);

  pinMode(PULSE_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  Wire.begin(D2, D1);
  Wire.setClock(100000);

  Serial.println();
  Serial.println("Patient Health Monitoring Starting...");

  if (initializeMPU()) {
    Serial.println("MPU6050 Connected");
  } else {
    Serial.println("MPU6050 Not Detected!");
  }

  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized");

  lastPulseSample = millis();
  lastDHTRead = millis();
  lastMPURead = millis();
  lastSendTime = millis();
}

// -------- Main Loop --------
void loop() {

  kiwisiot.run();

  // Pulse sampling
  readPulseSensor();

  unsigned long now = millis();

  // DHT11 every 2 seconds
  if (now - lastDHTRead >= 2000) {

    lastDHTRead = now;

    readDHT11();
  }

  // MPU6050 every 100 milliseconds
  if (now - lastMPURead >= 100) {

    lastMPURead = now;

    readMPU6050();
  }

  // Check alerts
  checkAlerts();

  // Serial display every 2 seconds
  if (now - lastDisplayTime >= 2000) {

    lastDisplayTime = now;

    displayData();
  }

  // KiwisIoT update every 5 seconds
  if (now - lastSendTime >= 5000) {

    lastSendTime = now;

    sendToKiwisIoT();
  }

  yield();
}
