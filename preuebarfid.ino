#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
#define LED_PIN 3
#define BTN_READ 2
#define BTN_REGISTER 4

MFRC522 rfid(SS_PIN, RST_PIN);

byte tarjetaValida[4];
bool tarjetaRegistrada = false;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_READ, INPUT_PULLUP);
  pinMode(BTN_REGISTER, INPUT_PULLUP);

  Serial.println("Sistema RFID listo");
}

void loop() {

  if (digitalRead(BTN_REGISTER) == LOW) {
    registrarTarjeta();
  }

  if (digitalRead(BTN_READ) == LOW) {
    leerTarjeta();
  }
}

void registrarTarjeta() {

  Serial.println("Modo registro activado");
  Serial.println("Acerque una tarjeta...");

  while (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial());

  for (byte i = 0; i < 4; i++) {
    tarjetaValida[i] = rfid.uid.uidByte[i];
  }

  tarjetaRegistrada = true;

  Serial.println("Tarjeta registrada correctamente");

  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);


  if (digitalRead(BTN_REGISTER) == LOW) {
    registrarTarjeta();
  }

  if (digitalRead(BTN_READ) == LOW) {
    leerTarjeta();
  }

  rfid.PICC_HaltA();
}

void leerTarjeta() {

  if (!tarjetaRegistrada) {
    Serial.println("No hay tarjeta registrada");
    delay(1000);
    return;
  }

  Serial.println("Modo lectura activado");
  Serial.println("Acerque tarjeta...");

  while (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial());

  bool acceso = true;

  for (byte i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != tarjetaValida[i]) {
      acceso = false;
    }
  }

  if (acceso) {

    Serial.println("Acceso permitido");

    digitalWrite(LED_PIN, HIGH);
    delay(5000);
    digitalWrite(LED_PIN, LOW);
    leerTarjeta();

  } else {

    Serial.println("Acceso denegado");

    for (int i = 0; i < 2; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(300);
      digitalWrite(LED_PIN, LOW);
      delay(300);
    }
    leerTarjeta();
  }


if (digitalRead(BTN_REGISTER) == LOW) {
    registrarTarjeta();
  }

  if (digitalRead(BTN_READ) == LOW) {
    leerTarjeta();
  }
  rfid.PICC_HaltA();
}