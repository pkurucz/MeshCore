#include <Arduino.h>
#include <SPI.h>
#include <RadioLib.h>

SPIClass radioSPI(FSPI);
SX1262 radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, radioSPI);

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(TR_SWITCH_PIN, OUTPUT);
  digitalWrite(TR_SWITCH_PIN, HIGH);

  radioSPI.begin(P_LORA_SCLK, P_LORA_MISO, P_LORA_MOSI, P_LORA_NSS);
  int state = radio.begin(LORA_FREQ, LORA_BW, LORA_SF, LORA_CR, RADIOLIB_SX126X_SYNC_WORD_PRIVATE, LORA_TX_POWER, 16, 1.8, false);
  Serial.printf("RX_PROBE init=%d\n", state);
  if (state == RADIOLIB_ERR_NONE) {
    radio.setRxBoostedGainMode(true);
    radio.startReceive();
  }
}

void loop() {
  Serial.printf("RX_PROBE rssi=%.1f busy=%d dio1=%d\n",
                radio.getRSSI(false), digitalRead(P_LORA_BUSY), digitalRead(P_LORA_DIO_1));
  delay(500);
}
