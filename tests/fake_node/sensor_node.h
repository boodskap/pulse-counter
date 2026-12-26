// Stands in for the shared sensor_node.h: settings, a flash with one file, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);
void beforeRestart();

extern sensorlink::Items<sensorlink::kMaxSettings> fakeSettings;
extern uint8_t fakeFile[64];
extern size_t fakeFileSize;
extern int fakeWrites;
inline int32_t setting(uint8_t code) { return fakeSettings.get(code, 0); }
inline bool readFile(const char*, void* data, size_t size) {
  if (fakeFileSize != size) return false;
  memcpy(data, fakeFile, size);
  return true;
}
inline bool writeFile(const char*, const void* data, size_t size) {
  memcpy(fakeFile, data, size);
  fakeFileSize = size;
  fakeWrites++;
  return true;
}
inline void beginNode() {
  prepareSensor();
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) fakeSettings.add(i.code, i.value);
}
inline void runNode() {}
