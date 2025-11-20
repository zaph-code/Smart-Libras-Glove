# Smart-Libras-Glove

A **Smart-Libras-Glove** é uma luva assistiva de baixo custo capaz de
**interpretar movimentos e configurações da mão em LIBRAS** e
**converter automaticamente para áudio**.\
O projeto utiliza sensores de movimento e flexão integrados a um
**Arduino Nano** para capturar sinais em tempo real, processá-los e
enviar o som correspondente para um dispositivo de reprodução.

Este repositório contém **o código-fonte**, **documentação** e
**arquivos do projeto**.

------------------------------------------------------------------------

## 🚀 Objetivo do Projeto

Desenvolver uma solução acessível que auxilie na comunicação entre
pessoas surdas e ouvintes, utilizando:

-   Hardware simples e barato\
-   Algoritmos de interpretação de movimentos\
-   Processamento eficiente em microcontroladores\
-   Reprodução de áudio instantânea

------------------------------------------------------------------------

## 🧠 Como Funciona

### 1. Movimento e orientação da mão

-   Sensor **MPU6050** (acelerômetro + giroscópio)

### 2. Flexão dos dedos

-   **6 potenciômetros** que medem a curvatura dos dedos

### Processo geral:

1.  Sensores capturam movimento e flexão\
2.  Arduino Nano processa os dados\
3.  Algoritmo identifica o gesto\
4.  Áudio correspondente é reproduzido

------------------------------------------------------------------------

## 🧩 Componentes Utilizados

  Componente            Quantidade   Função
  --------------------- ------------ ----------------------
  Arduino Nano          1            Microcontrolador
  MPU6050               1            Medição de movimento
  Potenciômetros        6            Flexão dos dedos
  Bateria Li-ion 3.7V   1            Alimentação

------------------------------------------------------------------------

## 🛠️ Como Executar

1.  Instale bibliotecas no Arduino IDE: **MPU6050**
2.  Conecte os sensores:
    -   MPU6050: SDA → A4, SCL → A5
    -   Potenciômetros: A0--A5
3.  Faça o upload do código\
4.  Teste no monitor serial

------------------------------------------------------------------------

## 🔊 Sistema de Áudio

Executável em um computador utilizando Python.
Compatível com qualquer IDE!

------------------------------------------------------------------------

## 📈 Melhorias Futuras

-   IA para reconhecimento avançado\
-   App mobile\
-   Bluetooth\
-   Machine Learning\
-   Redução de tamanho e custo

------------------------------------------------------------------------

## 🤝 Contribuições

1.  Faça um fork\
2.  Crie uma branch\
3.  Envie um pull request

------------------------------------------------------------------------

## 👤 Autor

Projeto desenvolvido por **Evair Malveira**.

