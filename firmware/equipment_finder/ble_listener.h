// Listens to Bluetooth advertisements with the nRF52840's own 2.4 GHz radio, beside the LoRa radio,
// which is another chip. It only listens and never sends anything.
//
// It works the radio directly and does not use the Bluefruit library. That library starts Nordic's
// "SoftDevice", which takes the chip's power and clock registers for itself. sensor_node.h uses those
// to put the USB part to rest, so the two do not go together. Don't use both in one sketch.
#pragma once
#include <Arduino.h>

#include "ble_advert.h"

namespace ble {

class Listener {
 public:
  // Call this about every 50 ms while listening. It moves on to the next of the three channels that
  // tags use, and takes the messages that came: call next() until it returns false.
  void turn() {
    keepClockRunning();
    if (channel_ >= 0) stop();
    channel_ = (channel_ + 1) % 3;
    listen();
  }

  // Gives the radio a rest. turn() starts it again.
  void rest() {
    if (channel_ < 0) return;
    stop();
    channel_ = -1;
    // USB needs the same clock, so it goes on while the USB part runs
    if (!NRF_USBD->ENABLE) NRF_CLOCK->TASKS_HFCLKSTOP = 1;
  }

  bool next(Advert& out) {
    while (read_ != written_) {
      const Slot& slot = slots_[read_ % kSlots];
      const bool good = readAdvert(slot.packet, slot.rssiDbm, out);
      __DMB();
      read_ = read_ + 1;
      if (good) return true;
    }
    return false;
  }

  // Messages with a right checksum since the start, from any Bluetooth device.
  uint32_t heard() const { return heard_; }

  // Only for RADIO_IRQHandler below. A message has ended.
  void ended() {
    if (!NRF_RADIO->EVENTS_END) return;
    NRF_RADIO->EVENTS_END = 0;
    (void)NRF_RADIO->EVENTS_END;  // makes sure that it is written before this function ends
    if (NRF_RADIO->CRCSTATUS) {
      heard_ = heard_ + 1;
      if (written_ - read_ < kSlots - 1) {  // no room: this one is lost
        slots_[written_ % kSlots].rssiDbm = -static_cast<int8_t>(NRF_RADIO->RSSISAMPLE & 0x7F);
        __DMB();
        written_ = written_ + 1;
      }
    }
    NRF_RADIO->PACKETPTR = reinterpret_cast<uint32_t>(slots_[written_ % kSlots].packet);
    NRF_RADIO->TASKS_START = 1;
  }

 private:
  static constexpr uint32_t kSlots = 64;  // a power of two
  struct Slot {
    uint8_t packet[kPacketSize + 1];
    int8_t rssiDbm;
  };

  // Radio waves need the exact crystal clock. The USB library stops it when USB goes to rest.
  static void keepClockRunning() {
    constexpr uint32_t running = CLOCK_HFCLKSTAT_STATE_Msk | CLOCK_HFCLKSTAT_SRC_Msk;
    if ((NRF_CLOCK->HFCLKSTAT & running) == running) return;
    NRF_CLOCK->EVENTS_HFCLKSTARTED = 0;
    NRF_CLOCK->TASKS_HFCLKSTART = 1;
    for (int i = 0; i < 5 && (NRF_CLOCK->HFCLKSTAT & running) != running; i++) delay(1);
  }

  void stop() {
    NVIC_DisableIRQ(RADIO_IRQn);
    NRF_RADIO->SHORTS = 0;
    NRF_RADIO->EVENTS_DISABLED = 0;
    NRF_RADIO->TASKS_DISABLE = 1;
    // It takes a few microseconds
    for (int i = 0; i < 1000 && NRF_RADIO->STATE != RADIO_STATE_STATE_Disabled; i++) delayMicroseconds(1);
    NRF_RADIO->EVENTS_END = 0;
    NVIC_ClearPendingIRQ(RADIO_IRQn);
  }

  void listen() {
    static const uint8_t number[] = {37, 38, 39}, megahertz[] = {2, 26, 80};  // above 2400 MHz
    // Off and on again brings every register to its first value
    NRF_RADIO->POWER = 0;
    (void)NRF_RADIO->POWER;
    NRF_RADIO->POWER = 1;
    NRF_RADIO->MODE = RADIO_MODE_MODE_Ble_1Mbit;
    NRF_RADIO->FREQUENCY = megahertz[channel_];
    NRF_RADIO->DATAWHITEIV = number[channel_];
    // The address that every advertisement starts with: 0x8E89BED6
    NRF_RADIO->BASE0 = 0x89BED600;
    NRF_RADIO->PREFIX0 = 0x8E;
    NRF_RADIO->RXADDRESSES = 1;
    NRF_RADIO->PCNF0 = 8UL << RADIO_PCNF0_LFLEN_Pos | 1UL << RADIO_PCNF0_S0LEN_Pos;
    NRF_RADIO->PCNF1 = (kPacketSize - 2) << RADIO_PCNF1_MAXLEN_Pos | 3UL << RADIO_PCNF1_BALEN_Pos |
                       RADIO_PCNF1_ENDIAN_Little << RADIO_PCNF1_ENDIAN_Pos | RADIO_PCNF1_WHITEEN_Enabled << RADIO_PCNF1_WHITEEN_Pos;
    NRF_RADIO->CRCCNF = RADIO_CRCCNF_LEN_Three << RADIO_CRCCNF_LEN_Pos | RADIO_CRCCNF_SKIPADDR_Skip << RADIO_CRCCNF_SKIPADDR_Pos;
    NRF_RADIO->CRCPOLY = 0x00065B;
    NRF_RADIO->CRCINIT = 0x555555;
    NRF_RADIO->PACKETPTR = reinterpret_cast<uint32_t>(slots_[written_ % kSlots].packet);
    // Starts by itself when it is ready, and measures the strength of each message
    NRF_RADIO->SHORTS = RADIO_SHORTS_READY_START_Msk | RADIO_SHORTS_ADDRESS_RSSISTART_Msk;
    NRF_RADIO->EVENTS_END = 0;
    NRF_RADIO->INTENSET = RADIO_INTENSET_END_Msk;
    NVIC_SetPriority(RADIO_IRQn, 3);
    NVIC_ClearPendingIRQ(RADIO_IRQn);
    NVIC_EnableIRQ(RADIO_IRQn);
    NRF_RADIO->TASKS_RXEN = 1;
  }

  int channel_ = -1;
  volatile uint32_t written_ = 0, read_ = 0, heard_ = 0;
  Slot slots_[kSlots] = {};
};

inline Listener& listener() {
  static Listener one;
  return one;
}

}  // namespace ble

extern "C" void RADIO_IRQHandler(void) { ble::listener().ended(); }
