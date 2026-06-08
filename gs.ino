#include <ESP32Servo.h>

// --- Definições de Pinos (Mapeamento Direto GPIO) ---
const int pinPan = 0;     // GPIO 0
const int pinTilt = 2;    // GPIO 2
const int pinLaser = 15;  // GPIO 15

const int btnPanUp = 12;    // GPIO 12
const int btnPanDown = 13;  // GPIO 13
const int btnTiltUp = 14;   // GPIO 14
const int btnTiltDown = 4;  // GPIO 4
const int btnFire = 5;      // GPIO 5

// --- Variáveis de Controle ---
Servo servoPan;
Servo servoTilt;
int posPan = 90;
int posTilt = 90;

String palavraParaTransmitir = "ARTEMIS";

void setup() {
  Serial.begin(115200);

  servoPan.attach(pinPan);
  servoTilt.attach(pinTilt);

  pinMode(pinLaser, OUTPUT);
  digitalWrite(pinLaser, LOW);

  pinMode(btnPanUp, INPUT_PULLUP);
  pinMode(btnPanDown, INPUT_PULLUP);
  pinMode(btnTiltUp, INPUT_PULLUP);
  pinMode(btnTiltDown, INPUT_PULLUP);
  pinMode(btnFire, INPUT_PULLUP);

  servoPan.write(posPan);
  servoTilt.write(posTilt);
  Serial.println("Sistema Artemis Pronto. Posicione o laser e pressione FIRE.");
}

void loop() {
  // --- Lógica de Posicionamento ---
  if (digitalRead(btnPanUp) == LOW) {
    posPan = min(posPan + 2, 180);
    servoPan.write(posPan);
    delay(20);
  }
  if (digitalRead(btnPanDown) == LOW) {
    posPan = max(posPan - 2, 0);
    servoPan.write(posPan);
    delay(20);
  }
  if (digitalRead(btnTiltUp) == LOW) {
    posTilt = min(posTilt + 2, 180);
    servoTilt.write(posTilt);
    delay(20);
  }
  if (digitalRead(btnTiltDown) == LOW) {
    posTilt = max(posTilt - 2, 0);
    servoTilt.write(posTilt);
    delay(20);
  }

  // --- Lógica de Disparo ---
  if (digitalRead(btnFire) == LOW) {
    Serial.println("Iniciando transmissao: " + palavraParaTransmitir);
    transmitirPalavra(palavraParaTransmitir);
    Serial.println("Transmissao concluida.");
  }
}

// --- Funções de Transmissão ---
void transmitirPalavra(String palavra) {
  servoPan.detach();
  servoTilt.detach();
  delay(100);

  for (int i = 0; i < palavra.length(); i++) {
    enviarCaractere(palavra[i]);
    delay(500);
  }

  delay(100);
  servoPan.attach(pinPan);
  servoTilt.attach(pinTilt);
  servoPan.write(posPan);
  servoTilt.write(posTilt);
}

void enviarCaractere(char c) {
  if (c == 'A') {
    ponto();
    rastro();
  } else if (c == 'R') {
    ponto();
    rastro();
    ponto();
  } else if (c == 'T') {
    rastro();
  } else if (c == 'E') {
    ponto();
  } else if (c == 'M') {
    rastro();
    rastro();
  } else if (c == 'I') {
    ponto();
    ponto();
  } else if (c == 'S') {
    ponto();
    ponto();
    ponto();
  }
}

void ponto() {
  digitalWrite(pinLaser, HIGH);
  delay(200);
  digitalWrite(pinLaser, LOW);
  delay(200);
}
void rastro() {
  digitalWrite(pinLaser, HIGH);
  delay(600);
  digitalWrite(pinLaser, LOW);
  delay(200);
}
