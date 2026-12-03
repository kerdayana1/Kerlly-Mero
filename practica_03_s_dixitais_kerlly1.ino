/*
  Programa para encender e apagar seis LEDs (pines 12 a 7)
  en intervalos controlados por variables e segundo o valor dunha
  cadea de texto (String) lida desde o monitor serie.
  Emprega directivas #define e unha función xenérica para evitar
  código repetitivo e mellorar o mantemento.

  Autora: Kerlly Mero
  Data: Decembro 2026
*/

// Definición de nemónicos dos pines dixitais segundo a cor de cada LED
#define LED_VERDE    12
#define LED_VERMELLO 11
#define LED_AMARELO  10
#define LED_AZUL     9
#define LED_LARANXA  8
#define LED_BRANCO   7

// Variables que controlan os intervalos de tempo (en milisegundos)
int tempoAcendido = 500;
int tempoApagado  = 500;
int repeticions   = 3;

// Variable textual para gardar a cor lida polo monitor serie
String cor = "";

// Función xenérica para controlar o parpadeo de calquera LED con tempos e repeticións configurables
void controlarLED(int pinLed, int tOn, int tOff, int veces) {
  for (int i = 0; i < veces; i++) {
    digitalWrite(pinLed, HIGH); // Acende o LED
    delay(tOn);                 // Espera o intervalo de acendido
    digitalWrite(pinLed, LOW);  // Apaga o LED
    delay(tOff);                // Espera o intervalo de apagado
  }
}

void setup() {
  // Configura os seis pines como saídas dixitais
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELLO, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_LARANXA, OUTPUT);
  pinMode(LED_BRANCO, OUTPUT);

  // Inicia o monitor serie
  Serial.begin(9600);
  Serial.println("Escribe unha cor: verde, vermello, amarelo, azul, laranxa, branco ou todos");
}

void loop() {
  // Comproba se hai datos enviados desde o monitor serie
  if (Serial.available() > 0) {
    cor = Serial.readString();
    cor.trim(); // Limpa saltos de liña ou espazos en branco

    Serial.print("Cor recibida: ");
    Serial.println(cor);

    // Avalía a cor introducida mediante bifurcacións if / else if
    if (cor == "verde") {
      controlarLED(LED_VERDE, tempoAcendido, tempoApagado, repeticions);
    } else if (cor == "vermello") {
      controlarLED(LED_VERMELLO, tempoAcendido * 2, tempoApagado, repeticions);
    } else if (cor == "amarelo") {
      controlarLED(LED_AMARELO, tempoAcendido / 2, tempoApagado / 2, repeticions + 2);
    } else if (cor == "azul") {
      controlarLED(LED_AZUL, tempoAcendido, tempoApagado * 2, repeticions);
    } else if (cor == "laranxa") {
      controlarLED(LED_LARANXA, tempoAcendido + 250, tempoApagado, repeticions);
    } else if (cor == "branco") {
      controlarLED(LED_BRANCO, tempoAcendido / 2, tempoApagado + 250, repeticions + 1);
    } else if (cor == "todos") {
      controlarLED(LED_VERDE, 250, 250, 2);
      controlarLED(LED_VERMELLO, 250, 250, 2);
      controlarLED(LED_AMARELO, 250, 250, 2);
      controlarLED(LED_AZUL, 250, 250, 2);
      controlarLED(LED_LARANXA, 250, 250, 2);
      controlarLED(LED_BRANCO, 250, 250, 2);
    } else {
      Serial.println("Cor non valida. Usa: verde, vermello, amarelo, azul, laranxa, branco ou todos.");
    }
  }
}