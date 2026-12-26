// Runs the sketch itself against a pretend contact. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "pulse_counter.ino"

uint32_t fakeMs = 4294900000u;  // the clock starts again soon after the start, to test that too
bool fakeClosed = false;
void (*fakeInterrupt)() = nullptr;
sensorlink::Items<sensorlink::kMaxSettings> fakeSettings;
uint8_t fakeFile[64];
size_t fakeFileSize = 0;
int fakeWrites = 0;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static uint16_t batteryMv = 4000;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  last.batteryMv = batteryMv;
  measure(last, 25);
  reported(receiverThere);
}
static void set(bool closed) {
  fakeClosed = closed;
  fakeInterrupt();
}
// Waits as sensor_node.h does: looks every 2 s, and sends an early report at once.
static uint32_t lookedAt = 0;
static void wait(uint32_t ms) {
  for (; ms; ms--) {
    delay(1);
    if (millis() - lookedAt < 2000) continue;
    lookedAt = millis();
    if (reportNow()) early++, round();
  }
}
// n pulses, one every periodMs, closed for closedMs, with chatter at both changes
static void pulses(int n, uint32_t periodMs, uint32_t closedMs, bool chatter = false) {
  for (int i = 0; i < n; i++) {
    set(true);
    if (chatter) { set(false); wait(1); set(true); wait(1); set(false); set(true); }
    wait(closedMs - (chatter ? 2 : 0));
    set(false);
    if (chatter) { wait(1); set(true); set(false); }
    wait(periodMs - closedMs - (chatter ? 1 : 0));
  }
}
static int32_t get(uint8_t code) { return last.values.get(code, -1); }
static bool near(int32_t value, int32_t wanted, int32_t off) { return std::abs(value - wanted) <= off; }

int main() {
  using namespace sensorlink;
  setup();
  lookedAt = millis();
  round();
  CHECK(last.values.count == 4 && last.values.list[0].code == kCount);
  CHECK(get(kCount) == 0 && get(kRunning) == 0 && get(kRate) == 0 && get(kSpeedRpm) == 0);
  wait(3600000);
  CHECK(early == 0);

  // A shaft at 1500 turns a minute: 25 pulses a second, the magnet closes the contact for 4 ms
  pulses(25 * 60, 40, 4);
  CHECK(early == 1 && get(kRunning) == 1);  // the start was told by itself
  round();
  CHECK(get(kCount) == 1500 && near(get(kSpeedRpm), 15000, 60) && near(get(kRate), 150000, 600));
  // Slower at once: within about 20 s it shows
  pulses(30 * 5, 200, 20);
  round();
  CHECK(near(get(kSpeedRpm), 3000, 30));
  // It stops. That is told after five minutes, and the count is right
  wait(4 * 60000);
  CHECK(early == 1);
  wait(70000);
  CHECK(early == 2 && get(kRunning) == 0 && get(kRate) == 0 && get(kSpeedRpm) == 0 && get(kCount) == 1650);

  // A contact that chatters counts once for each closing
  pulses(500, 60, 25, true);
  round();
  CHECK(get(kCount) == 2150);
  // The fastest it is meant for as delivered: 50 a second
  pulses(3000, 20, 10);
  round();
  CHECK(get(kCount) == 5150 && near(get(kSpeedRpm), 30000, 100));
  // A single knock is counted but is not a running machine
  wait(3600000);
  round();
  const int before = early;
  pulses(1, 1000, 100);
  wait(600000);
  CHECK(early == before);
  round();
  CHECK(get(kCount) == 5151 && get(kRunning) == 0);
  // The machine starts right after a long pause: the pause must not be part of the speed
  pulses(20, 500, 50);
  round();
  CHECK(get(kRunning) == 1 && near(get(kSpeedRpm), 1200, 20));
  // Slowing down shows although no further pulse comes
  wait(60000);
  round();
  CHECK(get(kRunning) == 1 && near(get(kRate), 100, 5));
  wait(600000);

  // A meter: one pulse is 10 litres, every 4 minutes; the dial stood at 1200 litres
  fakeSettings.change(kScale, 10000);
  fakeSettings.change(kOffset, 1200 - 51710);
  fakeSettings.change(kPulsesPerTurn, 0);
  fakeSettings.change(kHoldMin, 30);
  round();
  CHECK(last.values.count == 3 && get(kCount) == 1200);
  pulses(10, 240000, 60000);
  round();
  CHECK(get(kCount) == 1300 && near(get(kRate), 250, 2) && get(kRunning) == 1);

  // A report that got lost: the start or stop is told again
  receiverThere = false;
  wait(3600000);
  CHECK(runningTold && early > 0);
  receiverThere = true;
  wait(4000);
  CHECK(!runningTold);

  // Seven weeks without a pulse, longer than the clock can count
  for (int i = 0; i < 52 * 24; i++) { delay(3600000); update(); }
  lookedAt = millis();
  pulses(1, 1000, 100);
  round();
  CHECK(get(kCount) == 1310 && get(kRunning) == 0);

  // The count is written seldom, and also when the battery gets low
  const int writes = fakeWrites;
  pulses(10, 1000, 100);
  round();
  CHECK(fakeWrites == writes && savedPulses < totalPulses());
  batteryMv = 3500;
  round();
  CHECK(savedPulses == totalPulses() && fakeWrites > writes);
  // The power goes and comes back
  pulseLog = pulse::Log();
  pulsesBefore = 0;
  countLoaded = false;
  round();
  CHECK(get(kCount) == 1410);
  // A damaged file is not believed
  fakeFile[0] ^= 1;
  pulsesBefore = 0;
  countLoaded = false;
  round();
  CHECK(get(kCount) == 1200 - 51710);

  // The end of the scale
  CHECK(pulse::units(~0ULL, 1000000, 0) == INT32_MAX);
  CHECK(pulse::rate(60000000, 1000000) == INT32_MAX);
  std::printf(failures ? "%d checks FAILED\n" : "All checks passed\n", failures);
  return failures != 0;
}
