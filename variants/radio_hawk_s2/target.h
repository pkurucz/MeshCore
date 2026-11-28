#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/ESP32Board.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/SensorManager.h>

#ifdef DISPLAY_CLASS
  #include <helpers/ui/SSD1306Display.h>
#endif

class RadioHawkBoard : public ESP32Board {
public:
  void onBeforeTransmit() override {
    ESP32Board::onBeforeTransmit();
    digitalWrite(TR_SWITCH_PIN, HIGH);
  }

  void onAfterTransmit() override {
    digitalWrite(TR_SWITCH_PIN, LOW);
    ESP32Board::onAfterTransmit();
  }
};

extern RadioHawkBoard board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern SensorManager sensors;

#ifdef DISPLAY_CLASS
extern DISPLAY_CLASS display;
#endif

bool radio_init();
mesh::LocalIdentity radio_new_identity();
