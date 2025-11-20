#include <Wire.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>

MPU6050 mpu;
SoftwareSerial BT(10, 11); // RX, TX Bluetooth

const int sensorPins[9] = {A0, A1, A2, A3, A4, A5, A6, A7, A8};
float sensorValues[9];
int mode = 0; // 0=PT, 1=EN, 2=ES

// Variáveis para IFCE
bool girouDireita = false;
bool girouEsquerda = false;
unsigned long tempoUltimoMov = 0;
const unsigned long tempoReset = 2000;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed");
    BT.println("MPU6050 connection failed");
  }

  Serial.println("Sistema iniciado. Modo padrão: Português");
  BT.println("Modo: Português");
}

void loop() {
  // Leitura dos sensores
  float somaSensores = 0;
  Serial.print("Sensores: ");
  BT.print("Sensores: ");
  for (int i = 0; i < 9; i++) {
    sensorValues[i] = analogRead(sensorPins[i]) * (5.0 / 1023.0);
    somaSensores += sensorValues[i];

    Serial.print(sensorValues[i], 2);
    Serial.print(" ");
    BT.print(sensorValues[i], 2);
    BT.print(" ");
  }
  Serial.print("| Soma: ");
  Serial.println(somaSensores, 2);
  BT.print("| Soma: ");
  BT.println(somaSensores, 2);

  // Leitura do MPU6050
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

    // Análise dos sentidos com base nos eixos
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

  if (gz > 200) {
    Serial.println("Giroscópio: Rotação para Direita");
    BT.println("Giroscópio: Rotação para Direita");
  } else if (gz < -200) {
    Serial.println("Giroscópio: Rotação para Esquerda");
    BT.println("Giroscópio: Rotação para Esquerda");
  }
  // Detecta rotação no eixo Z
  if (gz > 200) {
    girouDireita = true;
    tempoUltimoMov = millis();
  } else if (gz < -200) {
    girouEsquerda = true;
    tempoUltimoMov = millis();
  }

  // Reseta flags
  if (millis() - tempoUltimoMov > tempoReset) {
    girouDireita = false;
    girouEsquerda = false;
  }

  // Muda o modo via Bluetooth
  if (BT.available()) {
    char c = BT.read();
    if (c == 'P' || c == 'p') {
      mode = 0;
      Serial.println("Modo alterado para Português");
      BT.println("Modo: Português");
    } else if (c == 'E' || c == 'e') {
      mode = 1;
      Serial.println("Modo alterado para Inglês");
      BT.println("Modo: Inglês");
    } else if (c == 'S' || c == 's') {
      mode = 2;
      Serial.println("Modo alterado para Espanhol");
      BT.println("Modo: Espanhol");
    }
  }
  // Avalia gestos conforme o modo
  switch (mode) {
    case 0: // Português
      //GESTO I
      if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("I");
        BT.println("I");
      }
      //GESTO F
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("F");
        BT.println("F");
      }
      //GESTO C
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("C");
        BT.println("C");
      }
      //GESTO E
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("E");
        BT.println("E");
      }
      //GESTO IFCE (sensores + rotação Z)
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) &&
               girouDireita && girouEsquerda) {
        Serial.println("IFCE");
        BT.println("IFCE");
        girouDireita = false;
        girouEsquerda = false;
      }
      //adicionar sinais
      break;

    case 1: // Inglês
      //GESTO I
      if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("I");
        BT.println("I");
      }
      //GESTO F
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("F");
        BT.println("F");
      }
      //GESTO C
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("C");
        BT.println("C");
      }
      //GESTO E
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("E");
        BT.println("E");
      }
      //adicionar sinais
      break;

    case 2: // Espanhol
      //GESTO I
      if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("I");
        BT.println("I");
      }
      //GESTO F
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("F");
        BT.println("F");
      }
      //GESTO C
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("C");
        BT.println("C");
      }
      //GESTO E
      else if (sensorValues[0] > A1_PT && sensorValues[0] < B1_PT &&
          sensorValues[1] > A2_PT && sensorValues[1] < B2_PT &&
          sensorValues[2] > A3_PT && sensorValues[2] < B3_PT &&
          sensorValues[3] > A4_PT && sensorValues[3] < B4_PT &&
          sensorValues[6] > A5_PT && sensorValues[6] < B5_PT &&
          sensorValues[7] > A6_PT && sensorValues[7] < B6_PT) {
        Serial.println("E");
        BT.println("E");
      }
      //adicionar sinais
      break;
  }

  delay(200);
}


