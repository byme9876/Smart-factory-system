#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "SmartFactory"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// WiFi Credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// DHT Sensor
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensor Pins
#define PIR_PIN 13
#define IR_PIN 14

// Output Pins
#define FAN_PIN 26
#define LIGHT_PIN 27
#define BUZZER_PIN 25

BlynkTimer timer;

// Variables
float temperature;
int pirState;
int irState;

// Function to send data to Blynk
void sendSensorData()
{
  // Read Temperature
  temperature = dht.readTemperature();

  // Read PIR Motion Sensor
  pirState = digitalRead(PIR_PIN);

  // Read IR Object Sensor
  irState = digitalRead(IR_PIN);

  // Display in Serial Monitor
  Serial.println("------ SMART FACTORY STATUS ------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Motion Detected: ");
  Serial.println(pirState);

  Serial.print("Object Detected: ");
  Serial.println(irState);

  // Send to Blynk Dashboard
  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, pirState);
  Blynk.virtualWrite(V2, irState);

  // Automatic Fan Control
  if (temperature > 30)
  {
    digitalWrite(FAN_PIN, HIGH);
    Serial.println("Fan ON");
    Blynk.virtualWrite(V3, 1);
  }
  else
  {
    digitalWrite(FAN_PIN, LOW);
    Serial.println("Fan OFF");
    Blynk.virtualWrite(V3, 0);
  }

  // Automatic Light Control using PIR
  if (pirState == HIGH)
  {
    digitalWrite(LIGHT_PIN, HIGH);
    Serial.println("Light ON");
    Blynk.virtualWrite(V4, 1);
  }
  else
  {
    digitalWrite(LIGHT_PIN, LOW);
    Serial.println("Light OFF");
    Blynk.virtualWrite(V4, 0);
  }

  // Buzzer Alert if Object Detected
  if (irState == LOW)
  {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("Object Detected - ALERT!");
    Blynk.virtualWrite(V5, 1);
  }
  else
  {
    digitalWrite(BUZZER_PIN, LOW);
    Blynk.virtualWrite(V5, 0);
  }

  Serial.println("--------------------------------");
}

void setup()
{
  // Serial Monitor
  Serial.begin(115200);

  // Pin Modes
  pinMode(PIR_PIN, INPUT);
  pinMode(IR_PIN, INPUT);

  pinMode(FAN_PIN, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Initialize DHT
  dht.begin();

  // Connect WiFi and Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Timer every 2 seconds
  timer.setInterval(2000L, sendSensorData);

  Serial.println("Smart Factory System Started");
}

void loop()
{
  Blynk.run();
  timer.run();
}