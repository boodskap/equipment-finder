// Equipment finder: Seeed XIAO nRF52840 + Wio-SX1262 + a button and a buzzer. One reader per room.
// The XIAO's own 2.4 GHz radio listens for bought Bluetooth tags, and the LoRa radio reports how
// strongly each one is heard. A USB phone charger gives the power, with the battery for power cuts.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include "ble_listener.h"
#include "sensor_node.h"
#include "tag_watch.h"

constexpr uint8_t PIN_BUTTON = D0;  // to GND
constexpr uint8_t PIN_BUZZER = D6;  // signal pin of the buzzer board
constexpr uint32_t SETTLE_MS = 30000;       // after a start, before "no tag here" can be believed
constexpr uint32_t EARLY_EVERY_MS = 60000;  // at most one early report in this time

// ---------- Listening, in a task of its own, so that the LoRa radio never holds it up ----------

// What the listening task found, for the main program.
struct News {
  bool listening;  // false in a long power cut, and just after a start
  bool mainsOn;
  uint8_t heard, here;  // one bit for each place
  int8_t dbm[tags::kTags];
  uint32_t at;  // millis() when this was found
};
News news = {};

// What the last report that arrived said.
struct Told {
  bool listening, mainsOn;
  uint8_t here;
};

// What the main program wants from the listening task.
struct Wanted {
  uint32_t numbers[tags::kTags];
  int limitDbm;
  bool batteryEnough;
};
Wanted wanted = {{}, -80, true};

volatile uint32_t learnt = 0;       // a tag's number on its way from the button to the settings
volatile uint8_t beepsWanted = 0;   // the answer: its place, or NO_ROOM
constexpr uint8_t NO_ROOM = 255;

tags::Room room;
tags::Finder finder;
tags::Steady<bool> mains(false, 3000);
bool finding = false, buttonWasDown = false;
bool listening = false;
uint32_t listeningSince = 0;

template <typename T>
T copyOf(const T& shared) {
  taskENTER_CRITICAL();
  const T copy = shared;
  taskEXIT_CRITICAL();
  return copy;
}

template <typename T>
void share(T& shared, const T& value) {
  taskENTER_CRITICAL();
  shared = value;
  taskEXIT_CRITICAL();
}

bool chargerGives5V() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

void beep(int times, uint32_t ms) {
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(250);
    digitalWrite(PIN_BUZZER, BUZZER_ON);
    delay(ms);
    digitalWrite(PIN_BUZZER, !BUZZER_ON);
  }
}

// The button starts a search for the tag that is held against the case.
void lookAfterButton(uint32_t now) {
  const bool down = digitalRead(PIN_BUTTON) == LOW;
  const bool pressed = down && buttonWasDown;  // still down after 50 ms: not a disturbance
  buttonWasDown = down;
  if (pressed && !finding && listening && learnt == 0 && beepsWanted == 0) {
    finding = true;
    beep(1, 60);
    finder.start(millis());
    return;
  }
  if (beepsWanted) {
    if (beepsWanted == NO_ROOM) beep(1, 1000);
    else beep(beepsWanted, 150);
    beepsWanted = 0;
  }
  if (!finding) return;
  uint32_t number = 0;
  const tags::Finder::Result result = finder.result(now, LEARN_DBM, number);
  if (result == tags::Finder::kBusy) return;
  finding = false;
  if (result == tags::Finder::kFound) {
    LOG("The nearest tag has the number %lu (%06lX)\n", static_cast<unsigned long>(number), static_cast<unsigned long>(number));
    // With a computer connected, the number is only shown, to be typed in somewhere else
    if (!Serial) learnt = number;
    return;
  }
  LOG("%s\n", result == tags::Finder::kNothingNear ? "No tag near enough"
              : result == tags::Finder::kTwoNear   ? "Two tags are equally near"
                                                   : "This tag changes its address, so it can't be used");
  beep(1, 1000);
}

// One step, about every 50 ms.
void listenRound() {
  const uint32_t now = millis();
  const Wanted want = copyOf(wanted);
  const bool mainsOn = mains.look(chargerGives5V(), now);
  for (int i = 0; i < tags::kTags; i++) room.lookFor(i, want.numbers[i]);

  if (mainsOn || want.batteryEnough) {
    if (!listening) listeningSince = now;
    listening = true;
    ble::listener().turn();
    ble::Advert advert;
    while (ble::listener().next(advert)) {
      room.hear(advert.number(), advert.rssiDbm, now);
      if (finding) finder.hear(advert.number(), advert.fixedAddress, advert.rssiDbm, LEARN_DBM);
    }
  } else if (listening) {
    listening = finding = false;
    ble::listener().rest();
    room.forgetAll();
  }
  room.look(now, want.limitDbm);
  lookAfterButton(now);

  News found = {};
  found.listening = listening && now - listeningSince >= SETTLE_MS;
  found.mainsOn = mainsOn;
  found.at = now;
  found.here = room.here();
  for (int i = 0; i < tags::kTags; i++) {
    if (!room.heard(i)) continue;
    found.heard |= 1u << i;
    found.dbm[i] = static_cast<int8_t>(room.dbm(i));
  }
  share(news, found);
}

void listeningTask(void*) {
  while (true) {
    listenRound();
    delay(listening ? 50 : 200);
  }
}

// ---------- Reporting, in the main program ----------

Told told = {}, inReport = {};
tags::Steady<uint8_t> hereSteady(0, 20000);   // somebody who only walks past with a tag is no news
tags::Steady<bool> mainsSteady(false, 60000);  // nor is a flicker of the power
uint32_t reportedAt = 0;

void tellListeningTask() {
  static bool enough = true;
  const uint16_t batteryMv = readBatteryMv();
  if (batteryMv < BATTERY_LISTEN_MV) enough = false;
  if (batteryMv > BATTERY_LISTEN_MV + 100) enough = true;
  Wanted now;
  for (int i = 0; i < tags::kTags; i++) now.numbers[i] = setting(sensorlink::kTagNumber1 + i);
  now.limitDbm = setting(sensorlink::kThreshold);
  now.batteryEnough = enough;
  share(wanted, now);
}

// Puts a tag that the button found into the first empty place, and answers with that many beeps.
void keepLearntTag() {
  const uint32_t number = learnt;
  if (number == 0) return;
  int place = -1;
  for (int i = tags::kTags - 1; i >= 0; i--) if (setting(sensorlink::kTagNumber1 + i) == 0) place = i;
  for (int i = 0; i < tags::kTags; i++) if (setting(sensorlink::kTagNumber1 + i) == static_cast<int32_t>(number)) place = i;
  if (place >= 0 && setting(sensorlink::kTagNumber1 + place) == 0) {
    settings.product.change(sensorlink::kTagNumber1 + place, number);
    saveSettings(settings);
    describeNext = true;  // the receiver's page shows it with the next report
  }
  beepsWanted = place < 0 ? NO_ROOM : place + 1;
  learnt = 0;
}

// If the listening task ever hangs, its last findings must not be reported for ever.
News latestNews() {
  News n = copyOf(news);
  if (millis() - n.at > 30000) {
    n.listening = false;
    n.heard = n.here = 0;
    n.mainsOn = chargerGives5V();
  }
  return n;
}

Told worthTelling() {
  const News n = latestNews();
  const uint32_t now = millis();
  return {n.listening, mainsSteady.look(n.mainsOn, now), hereSteady.look(n.here, now)};
}

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  digitalWrite(PIN_BUZZER, !BUZZER_ON);
  pinMode(PIN_BUZZER, OUTPUT);
  beep(1, 60);  // the buzzer works
}

// Asked every half second while the reader waits between two reports.
bool reportNow() {
  keepLearntTag();
  tellListeningTask();
  const Told is = worthTelling();
  if (millis() - reportedAt < EARLY_EVERY_MS && told.listening == is.listening) return false;
  return is.listening != told.listening || is.mainsOn != told.mainsOn || is.here != told.here;
}

void measure(sensorlink::Report& report, float) {
  tellListeningTask();
  const News n = latestNews();
  inReport = worthTelling();
  if (n.listening) {
    int count = 0;
    for (int i = 0; i < tags::kTags; i++) count += inReport.here >> i & 1;
    report.values.add(sensorlink::kCount, count);
    for (int i = 0; i < tags::kTags; i++) {
      if (n.heard >> i & 1) report.values.add(sensorlink::kTagSignal1 + i, n.dbm[i]);
    }
  }
  report.values.add(sensorlink::kMainsOn, n.mainsOn);
}

void reported(bool delivered) {
  if (!delivered) return;
  told = inReport;
  reportedAt = millis();
}

void setup() {
  beginNode();
  tellListeningTask();
  xTaskCreate(listeningTask, "listen", 768, nullptr, TASK_PRIO_NORMAL, nullptr);
}
void loop() { runNode(); }
