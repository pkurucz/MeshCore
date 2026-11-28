#include <Arduino.h>
#include "target.h"

RadioHawkBoard board;

static SPIClass radio_spi;
RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, radio_spi);
WRAPPER_CLASS radio_driver(radio, board);

ESP32RTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);
SensorManager sensors;

#ifdef DISPLAY_CLASS
DISPLAY_CLASS display;
#endif

bool radio_init() {
  pinMode(INTERNAL_ACC_EN_PIN, OUTPUT);
  digitalWrite(INTERNAL_ACC_EN_PIN, LOW);

  pinMode(EXTERNAL_ACC_EN_PIN, OUTPUT);
  digitalWrite(EXTERNAL_ACC_EN_PIN, LOW);

  fallback_clock.begin();
  rtc_clock.begin(Wire);

  pinMode(TR_SWITCH_PIN, OUTPUT);
  digitalWrite(TR_SWITCH_PIN, HIGH);

  pinMode(P_LORA_TX_LED, OUTPUT);
  digitalWrite(P_LORA_TX_LED, HIGH);

  return radio.std_init(&radio_spi);
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);
}
