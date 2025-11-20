#include <Wire.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>

MPU6050 mpu;
SoftwareSerial BT(10, 11); // RX, TX Bluetooth

const int sensorPins[6] = {A0, A1, A2, A3, A6, A7};
float sensorValues[6];

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed");
    BT.println("MPU6050 connection failed");
  } else {
    Serial.println("MPU6050 conectado!");
    BT.println("MPU6050 conectado!");
  }
}

void loop() {
  // Leitura dos sensores
  float soma = 0;
  Serial.print("Sensores: ");
  BT.print("Sensores: ");
  for (int i = 0; i < 6; i++) {
    sensorValues[i] = analogRead(sensorPins[i]) * (5.0 / 1023.0);
    soma += sensorValues[i];

    Serial.print(sensorValues[i], 2);
    Serial.print(" ");
    BT.print(sensorValues[i], 2);
    BT.print(" ");
  }
  Serial.print("| Soma: ");
  Serial.println(soma, 2);
  BT.print("| Soma: ");
  BT.println(soma, 2);

  // Leitura do MPU6050
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Análise dos sentidos - Acelerômetro
  if (ax > 2000) {
    Serial.println("Acelerômetro: Frente");
    BT.println("Acelerômetro: Frente");
  } else if (ax < -2000) {
    Serial.println("Acelerômetro: Trás");
    BT.println("Acelerômetro: Trás");
  }

  if (ay > 2000) {
    Serial.println("Acelerômetro: Direita");
    BT.println("Acelerômetro: Direita");
  } else if (ay < -2000) {
    Serial.println("Acelerômetro: Esquerda");
    BT.println("Acelerômetro: Esquerda");
  }

  if (az > 12000) {
    Serial.println("Acelerômetro: Para cima");
    BT.println("Acelerômetro: Para cima");
  } else if (az < 8000) {
    Serial.println("Acelerômetro: Para baixo");
    BT.println("Acelerômetro: Para baixo");
  }

  // Análise dos sentidos - Giroscópio
  if (gz > 200) {
    Serial.println("Giroscópio: Rotação para Direita");
    BT.println("Giroscópio: Rotação para Direita");
  } else if (gz < -200) {
    Serial.println("Giroscópio: Rotação para Esquerda");
    BT.println("Giroscópio: Rotação para Esquerda");
  }

  delay(300);
}
