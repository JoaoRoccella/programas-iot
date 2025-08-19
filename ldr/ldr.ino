#include <Arduino.h>
#include <Servo.h>

// Pinos
const int ldrPin = A0;
const int ledEscuro = 8;    // LED acende em pouca luz
const int ledClaro  = 9;    // LED acende em muita luz
const int servo = 10;       // Pino do servo motor

Servo persiana;             // Cria um objeto Servo para controlar as persianas

// Função para classificar a luminosidade
String faixaLuz(int valor) {
  if (valor < 150) return "Escuro";
  else if (valor < 500) return "Luzes apagadas";
  else if (valor < 800) return "Luzes acesas";
  else return "Iluminação natural";
}

void setup() {
  Serial.begin(9600);
  pinMode(ledEscuro, OUTPUT);
  pinMode(ledClaro, OUTPUT);
  persiana.attach(servo); // Anexa o servo motor ao pino
  persiana.write(0); // Inicializa o servo na posição fechada
}

void loop() {
  int sensorValue = analogRead(ldrPin); // Valor bruto 0-1023
  float voltage = sensorValue * (5.0 / 1023.0); // Converte para volts
  int percentual = map(sensorValue, 0, 1023, 0, 100); // Converte para 0-100%

  // Impressão no monitor serial
  Serial.print("Luz: ");
  Serial.print(percentual);
  Serial.print("% (");
  Serial.print(faixaLuz(sensorValue));
  Serial.print(") | Valor bruto: ");
  Serial.print(sensorValue);
  Serial.print(" | Volts: ");
  Serial.println(voltage);

  // Controle de LEDs
  if (percentual < 15) { // Escuro, acender luzes auxiliares
    digitalWrite(ledEscuro, HIGH);
    digitalWrite(ledClaro, LOW);
    persiana.write(0); // Abre as persianas
  } 
  else if (percentual > 90) { // Luz natural, fechar persianas
    digitalWrite(ledEscuro, LOW);
    digitalWrite(ledClaro, HIGH);
    persiana.write(180); // Fecha as persianas
  } 
  else { // Luz normal, manter persianas fechadas
    digitalWrite(ledEscuro, LOW);
    digitalWrite(ledClaro, LOW);
    persiana.write(0);  
  }

  delay(1000); // Atualiza a cada 1 segundo
}
