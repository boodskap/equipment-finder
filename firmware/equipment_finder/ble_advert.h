// Reads the short messages that Bluetooth tags send out for everybody ("advertising").
// Plain C++ without Arduino, so that it can be tested on a computer.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace ble {

constexpr size_t kMostData = 31;
constexpr size_t kPacketSize = 2 + 6 + kMostData;  // head, address, data

struct Advert {
  uint8_t address[6] = {};  // as it is written on a tag: address[0] is the first pair of digits
  bool fixedAddress = false;  // false: this device changes its address by itself, so it can't be found again
  int8_t rssiDbm = 0;
  uint8_t size = 0;
  uint8_t data[kMostData] = {};

  // The last six hexadecimal digits of the address as a number, as in the settings tag_number_1 to _6.
  uint32_t number() const {
    return static_cast<uint32_t>(address[3]) << 16 | static_cast<uint32_t>(address[4]) << 8 | address[5];
  }
};

// packet is what the radio put in memory: one byte with the type, one with the length, and the rest.
// Returns false if it is not an advertisement with a sender, such as another device's question.
inline bool readAdvert(const uint8_t* packet, int8_t rssiDbm, Advert& out) {
  const uint8_t type = packet[0] & 0x0F, length = packet[1];
  // 0 can be connected to, 1 calls one device, 2 only tells, 4 answers a question, 6 can be asked
  if (type != 0 && type != 1 && type != 2 && type != 4 && type != 6) return false;
  if (length < 6 || length > 6 + kMostData) return false;
  for (int i = 0; i < 6; i++) out.address[i] = packet[2 + 5 - i];  // travels with the last digits first
  // Bit 6: a random address. Its two highest bits say which kind: only 11 stays the same.
  out.fixedAddress = !(packet[0] & 0x40) || out.address[0] >> 6 == 3;
  out.rssiDbm = rssiDbm;
  out.size = type == 1 ? 0 : length - 6;  // type 1 has the other device's address there
  memcpy(out.data, packet + 8, out.size);
  return true;
}

}  // namespace ble
