// Pulse and speed counter: Seeed XIAO nRF52840 + Wio-SX1262 + a contact, a magnet switch or a
// proximity sensor. Counts pulses while the chip sleeps, and works out the rate, the speed and whether
// the machine runs. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor
// product shares.
#include "pulse_math.h"
#include "sensor_node.h"

// The contact is between this pin and GND, or the optocoupler pulls the pin to GND. A resistor on the
// board pulls it up: the chip's own pull-up would use far more while the contact is closed.
constexpr uint8_t PIN_PULSE = D6;

pulse::Input input;
pulse::Log pulseLog;
volatile uint32_t pauseMs = 5;  // debounce_ms, copied here because an interrupt needs it

void onPulseChange() {
  const uint32_t now = millis();
  if (input.change(digitalRead(PIN_PULSE) == LOW, now, pauseMs)) pulseLog.pulse(now);
}

// ---------- The count, kept when the power goes ----------

struct SavedCount {
  uint64_t pulses;
  uint64_t inverse;  // ~pulses, to find damage
};
constexpr const char* COUNT_FILE = "/count";
// Not more often, to spare the flash. A machine's stop is a good moment, because nothing is missed.
constexpr uint32_t SAVE_EVERY_MS = 2UL * 3600 * 1000, SAVE_AT_STOP_MS = 20UL * 60 * 1000;

bool countLoaded = false;
uint64_t pulsesBefore = 0;  // from before the last power-up
uint64_t savedPulses = 0;
uint32_t savedAt = 0;

uint64_t totalPulses() {
  noInterrupts();
  const uint64_t pulses = pulsesBefore + pulseLog.pulses();
  interrupts();
  return pulses;
}

void loadCount() {
  SavedCount saved;
  if (readFile(COUNT_FILE, &saved, sizeof(saved)) && saved.inverse == ~saved.pulses) pulsesBefore = saved.pulses;
  savedPulses = pulsesBefore;
  countLoaded = true;
}

void saveCount() {
  const uint64_t pulses = totalPulses();
  if (pulses == savedPulses) return;
  const SavedCount saved = {pulses, ~pulses};
  if (!writeFile(COUNT_FILE, &saved, sizeof(saved))) return;
  savedAt = millis();
  savedPulses = pulses;
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  pinMode(PIN_PULSE, INPUT);
  delay(20);  // the capacitor on the pin has to charge first
  input.begin(digitalRead(PIN_PULSE) == LOW, millis());
  attachInterrupt(PIN_PULSE, onPulseChange, CHANGE);
}

bool runningTold = false;    // as the receiver knows it
bool runningInReport = false;

void update() {
  const uint32_t holdMs = setting(sensorlink::kHoldMin) * 60000UL;
  noInterrupts();
  const uint32_t now = millis();
  input.look(now);
  pulseLog.update(now, holdMs);
  interrupts();
}

void measure(sensorlink::Report& report, float) {
  if (!countLoaded) loadCount();
  pauseMs = setting(sensorlink::kDebounceMs);
  update();
  noInterrupts();
  const uint32_t perMinute = pulseLog.milliPerMinute(millis());
  runningInReport = pulseLog.running();
  interrupts();

  const int32_t scale = setting(sensorlink::kScale), perTurn = setting(sensorlink::kPulsesPerTurn);
  report.values.add(sensorlink::kCount, pulse::units(totalPulses(), scale, setting(sensorlink::kOffset)));
  report.values.add(sensorlink::kRunning, runningInReport);
  report.values.add(sensorlink::kRate, pulse::rate(perMinute, scale));
  if (perTurn > 0) report.values.add(sensorlink::kSpeedRpm, pulse::speed(perMinute, perTurn));

  const uint32_t sinceSaved = millis() - savedAt;
  if (report.batteryMv < BATTERY_SAVE_MV || sinceSaved >= SAVE_EVERY_MS || (!runningInReport && sinceSaved >= SAVE_AT_STOP_MS)) saveCount();
}

// A start or a stop is told at once, not at the next report.
bool reportNow() {
  update();
  return pulseLog.running() != runningTold;
}

void reported(bool delivered) {
  if (delivered) runningTold = runningInReport;
}

void beforeRestart() {
  if (countLoaded) saveCount();
}

void setup() { beginNode(); }
void loop() { runNode(); }
