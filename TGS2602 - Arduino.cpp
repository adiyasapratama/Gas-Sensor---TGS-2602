#include <Arduino.h>
#include <SoftwareSerial.h>

SoftwareSerial Serial2 (2, 3); // 2 rx, 3 tx
String data;
float ppm;

// Pin definitions
const int sensorPin = A0;     // Analog pin connected to sensor output
const int RL = 10000;         // Load resistor value (Ohms)
const float Vc = 5.0;         // Circuit voltage (V)

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600);
  analogReference(DEFAULT);   // Default is 5V on most Arduino boards
}

void loop() {
  int analogValue = analogRead(sensorPin);         // Read analog voltage
  float Vout = (analogValue / 1023.0) * Vc;         // Convert to voltage
  if (Vout < 0.01) Vout = 0.01;
  float Rs = RL * ((Vc - Vout) / Vout);              // Calculate Rs
  float Ro = 6088.0410259301;   // Approximate Ro in clean air (tune for accuracy)
  float ratio = Rs / Ro;
  float A = 0.44;
  float B = 0.476;
  float ppm = pow((A / ratio), 1.0 / B);

  String message = String(Rs) + "," + String(ratio, 3) + "," + String(ppm, 2);
  // String message = String(analogValue) + "," + String(Vout, 3) + "," + String(Rs, 2) + "," + String(ratio, 3);
  Serial.println(message);
  Serial2.println(message);  // Send to ESP32

  while(Serial.available() > 0){
    delay(10);
    char d = Serial.read();
    data += d;
  }
  if (data.length() > 0){
    Serial2.print(data);
    data = "";
  }

  delay(1000);
}
