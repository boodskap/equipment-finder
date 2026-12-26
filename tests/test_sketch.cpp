// Runs the sketch on a computer with pretend tags.
#include <stdio.h>
#include <stdlib.h>

#include <functional>
#include <vector>

#include "Arduino.h"
#include "equipment_finder.ino"

uint32_t fakeMs = 5000;
FakePower fakePower = {1};
FakeSettings settings;
int fakeSaves = 0;
bool describeNext = false, Serial = false;
uint16_t fakeBatteryMv = 4100;
bool buttonDown = false, buzzerOn = false;
std::vector<uint32_t> beeps;  // how long each one was
uint32_t beepFrom = 0;

int digitalRead(uint8_t pin) { return pin == D0 && buttonDown ? LOW : HIGH; }
void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin != D6) return;
  const bool on = level == BUZZER_ON;
  if (on && !buzzerOn) beepFrom = fakeMs;
  if (!on && buzzerOn) beeps.push_back(fakeMs - beepFrom);
  buzzerOn = on;
}

int checks = 0;
#define CHECK(x) do { checks++; if (!(x)) { printf("line %d failed: %s\n", __LINE__, #x); exit(1); } } while (0)

struct Tag {
  uint8_t address[6];
  bool randomAddress;
  int dbm;            // how strongly it arrives; it jumps up and down by 8 dB
  uint32_t every;     // ms
  uint32_t next = 0;
};
std::vector<Tag> around;

std::vector<uint8_t> packetOf(const Tag& t, uint8_t type = 2) {
  std::vector<uint8_t> p = {static_cast<uint8_t>(type | (t.randomAddress ? 0x40 : 0)), 9};
  for (int i = 5; i >= 0; i--) p.push_back(t.address[i]);
  p.push_back(2); p.push_back(1); p.push_back(6);
  p.resize(ble::kPacketSize);
  return p;
}

// Lets time pass as on the board. Returns how many early reports went out.
int run(uint32_t ms, bool delivered = true, sensorlink::Report* last = nullptr) {
  int reports = 0;
  uint32_t looked = fakeMs;
  const uint32_t end = fakeMs + ms;
  while (fakeMs < end) {
    for (Tag& t : around) {
      if (fakeMs < t.next) continue;
      t.next = fakeMs + t.every;
      ble::listener().packets.push_back({packetOf(t), static_cast<int8_t>(t.dbm - 8 + rand() % 17)});
    }
    listenRound();
    if (fakeMs - looked >= SLEEP_STEP_MS) {
      looked = fakeMs;
      if (reportNow()) {
        sensorlink::Report r;
        measure(r, 25);
        reported(delivered);
        reports++;
        if (last) *last = r;
      }
    }
    delay(50);
  }
  return reports;
}

sensorlink::Report ask() {
  sensorlink::Report r;
  r.batteryMv = fakeBatteryMv;
  measure(r, 25);
  reported(true);
  return r;
}
bool has(const sensorlink::Report& r, uint8_t code) { return r.values.find(code) != nullptr; }
int32_t value(const sensorlink::Report& r, uint8_t code) { return r.values.get(code, -999); }

void press() { buttonDown = true; run(150); buttonDown = false; }

void testAdverts() {
  Tag t = {{0xC3, 0x00, 0x12, 0xAB, 0xCD, 0xEF}, true, -50, 1000};
  ble::Advert a;
  std::vector<uint8_t> p = packetOf(t);
  CHECK(ble::readAdvert(p.data(), -50, a) && a.number() == 0xABCDEF && a.fixedAddress && a.rssiDbm == -50 && a.size == 3 && a.data[2] == 6);
  t.address[0] = 0x5A;  // changes every few minutes, as an AirTag's or a phone's does
  CHECK(ble::readAdvert(packetOf(t).data(), -50, a) && !a.fixedAddress);
  t.randomAddress = false;  // the same digits as a maker's fixed address
  CHECK(ble::readAdvert(packetOf(t).data(), -50, a) && a.fixedAddress);
  for (int type : {3, 5, 7, 9}) CHECK(!ble::readAdvert(packetOf(t, type).data(), -50, a));
  p[1] = 5;
  CHECK(!ble::readAdvert(p.data(), -50, a));
  p[1] = 38;
  CHECK(!ble::readAdvert(p.data(), -50, a));
}

int main() {
  using namespace sensorlink;
  testAdverts();
  setup();
  CHECK(beeps.size() == 1);

  // Just after the start it does not say "no tag here"
  Report r = ask();
  CHECK(!has(r, kCount) && has(r, kMainsOn));
  CHECK(run(40000) == 1);
  CHECK(value(ask(), kCount) == 0);

  // A tag held against the case and the button: learnt in place 1, one beep
  around = {{{0xC3, 0, 1, 0xAB, 0xCD, 0xEF}, true, -35, 1000}, {{0xAC, 0x23, 0x3F, 0, 0, 7}, false, -70, 500}};
  beeps.clear();
  press();
  run(14000);
  CHECK(setting(kTagNumber1) == 0xABCDEF && setting(kTagNumber2) == 0);
  CHECK(beeps.size() == 2 && beeps[1] < 500 && fakeSaves == 1 && describeNext);
  // The same one again: the same place, nothing written
  beeps.clear(); press(); run(14000);
  CHECK(beeps.size() == 2 && fakeSaves == 1 && setting(kTagNumber2) == 0);
  // Another one gets place 2
  around[0].dbm = -90; around[1].dbm = -35;
  beeps.clear(); press(); run(15000);
  CHECK(setting(kTagNumber2) == 7 && beeps.size() == 3 && fakeSaves == 2);
  // Two at once, none, and one that changes its address: one long beep, nothing learnt
  around[0].dbm = -35;
  beeps.clear(); press(); run(15000);
  CHECK(beeps.size() == 2 && beeps[1] == 1000);
  around[0].dbm = around[1].dbm = -80;
  beeps.clear(); press(); run(15000);
  CHECK(beeps.size() == 2 && beeps[1] == 1000);
  around.push_back({{0x7A, 1, 2, 3, 4, 5}, true, -35, 1000});
  beeps.clear(); press(); run(15000);
  CHECK(beeps.size() == 2 && beeps[1] == 1000 && fakeSaves == 2);
  // With a computer connected the button only shows the number
  around.pop_back(); around[0].dbm = -35; settings.product.change(kTagNumber1, 0); Serial = true;
  press(); run(15000);
  CHECK(setting(kTagNumber1) == 0);
  Serial = false; settings.product.change(kTagNumber1, 0xABCDEF);
  // All six places taken
  for (int i = 2; i < 6; i++) settings.product.change(kTagNumber1 + i, 100 + i);
  around.push_back({{0xC9, 1, 2, 3, 4, 5}, true, -30, 1000}); around[0].dbm = -70;
  beeps.clear(); press(); run(15000);
  CHECK(beeps.size() == 2 && beeps[1] == 1000 && fakeSaves == 2);
  around.pop_back();

  // Tag 1 in the room, tag 2 heard faintly from next door
  around[0].dbm = -65; around[1].dbm = -92;
  run(120000); r = ask();
  CHECK(value(r, kCount) == 1 && abs(value(r, kTagSignal1) + 65) <= 5 && abs(value(r, kTagSignal2) + 92) <= 5 && !has(r, kTagSignal3));
  CHECK(value(r, kMainsOn) == 1 && r.values.count <= kMaxValues);
  // A tag right at the limit does not cause a storm of reports
  around[1].dbm = -80;
  int early = run(3600000);
  printf("a tag at the limit: %d early reports in an hour\n", early);
  CHECK(early <= 12);
  around[1].dbm = -92; run(300000); ask();
  // Somebody walks past with it for ten seconds: no early report
  around[1].dbm = -60; early = run(10000); around[1].dbm = -92;
  CHECK(early + run(120000) == 0);
  // It is brought in: told within a minute and a half, once
  around[1].dbm = -60;
  Report told_;
  CHECK(run(90000, true, &told_) == 1 && value(told_, kCount) == 2);
  // It leaves altogether: gone after three minutes, and its signal is left out
  around.pop_back();
  CHECK(run(120000) == 0 && run(120000, true, &told_) == 1);
  CHECK(value(told_, kCount) == 1 && !has(told_, kTagSignal2));
  // A slow tag, once every ten seconds, is still heard all the time
  around[0].every = 10000;
  CHECK(run(1200000) == 0 && value(ask(), kCount) == 1);
  // A tag's battery is changed for another tag in the settings: the old signal is not shown for it
  settings.product.change(kTagNumber1, 42);
  run(1000);
  CHECK(value(ask(), kCount) <= 1 && !has(ask(), kTagSignal1));
  settings.product.change(kTagNumber1, 0xABCDEF);
  run(120000); ask();

  // Power cut: told after a minute, goes on listening, and rests when the battery gets low
  fakePower.USBREGSTATUS = 0;
  CHECK(run(50000) == 0 && run(30000, true, &told_) == 1 && value(told_, kMainsOn) == 0 && value(told_, kCount) == 1);
  fakeBatteryMv = 3580; run(2000);
  CHECK(!ble::listener().on);
  CHECK(run(120000, true, &told_) == 1 && !has(told_, kCount) && !has(told_, kTagSignal1));
  fakePower.USBREGSTATUS = 1;
  CHECK(run(200000) >= 1 && ble::listener().on);
  CHECK(value(ask(), kCount) == 1 && value(ask(), kMainsOn) == 1);
  // Nobody hears the report: it keeps trying
  fakePower.USBREGSTATUS = 0;
  fakeBatteryMv = 4000;
  run(61000, false);
  CHECK(run(10000, false) > 1);
  // The clock starts again after 49 days without a false alarm
  fakePower.USBREGSTATUS = 1; run(120000); ask();
  const uint32_t left = 0xFFFFFFFF - fakeMs;
  around.clear(); fakeMs += left - 60000;
  around = {{{0xC3, 0, 1, 0xAB, 0xCD, 0xEF}, true, -65, 1000}};
  for (Tag& t : around) t.next = fakeMs;
  run(50000); r = ask();
  CHECK(value(r, kCount) == 1);
  for (int i = 0; i < 1000; i++) {
    ble::listener().packets.push_back({packetOf(around[0]), -65});
    listenRound();
    fakeMs += 200;
  }
  CHECK(value(ask(), kCount) == 1);
  // The listening task hangs: what it found last is not reported as if it were still true
  fakeMs += 40000;
  r = ask();
  CHECK(!has(r, kCount) && !has(r, kTagSignal1) && has(r, kMainsOn));
  printf("%d checks passed\n", checks);
}
