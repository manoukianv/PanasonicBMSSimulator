#include <Arduino.h>
#include <SoftwareSerial.h>

// Utiliser SoftwareSerial pour le bus LIN afin de garder le port série matériel pour le débogage
// NOTE : Pour une meilleure fiabilité, une carte avec plusieurs ports série matériels (comme une Arduino Mega) est recommandée.
//SoftwareSerial linSerial(2, 3); // RX, TX

// --- Transceiver Control Pins (exemple pour un MCP2004) ---
// const int LIN_CS_PIN = 5; // Chip Select, doit être HIGH pour activer
// const int LIN_TXE_PIN = 6; // Transmit Enable, non utilisé pour un esclave

const int pinSLP = 6;
const int pinTX = DD4;
const int pinRX = DD3;

SoftwareSerial softSerial(pinRX, pinTX);

//#include <LINBus_stack.h>

// Voltage range to send :
// 0..1 : warning low battery
// 2..4 : low battery (one dot)
// 5..7 : mid battery (two dot)
// 8 : full battery (3 dots)
int voltage = 8; // near full battery

void setup() {
  
  Serial.begin(9600);
  softSerial.begin(9600);

}

void loop() {

  // build message to send
  unsigned char buffer[5];
  int ind = 0;
  buffer[ind++] = 0x80;

  buffer[ind++] = voltage;

  buffer[ind++] = 0x0A;
  buffer[ind++] = 0x0D;


  //softSerial.write(buffer, 5);
  int nbsent = softSerial.write(buffer, ind);
  softSerial.flush();
  Serial.print("fin de write : ");
  Serial.println(nbsent);
  Serial.print("voltage : ");
  Serial.println(voltage);

  delay(500);
}