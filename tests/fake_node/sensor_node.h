// Stands in for the shared sensor_node.h: settings, a battery, and no LoRa radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

struct FakeSettings { sensorlink::Items<sensorlink::kMaxSettings> product; };
extern FakeSettings settings;
extern int fakeSaves;
extern bool describeNext;
extern uint16_t fakeBatteryMv;
extern bool Serial;
#define LOG(...) do {} while (0)
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
inline int32_t setting(uint8_t code) { return settings.product.get(code, 0); }
inline bool saveSettings(const FakeSettings&) { fakeSaves++; return true; }
inline void beginNode() {
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) settings.product.add(i.code, i.value);
  prepareSensor();
}
inline void runNode() {}
