// Stands in for the Bluetooth radio: the test puts packets in, as the radio would leave them in memory.
#pragma once
#include <deque>
#include <vector>

#include "ble_advert.h"

namespace ble {
class Listener {
 public:
  struct Packet { std::vector<uint8_t> bytes; int8_t rssiDbm; };
  std::deque<Packet> packets;
  bool on = false;
  void turn() { on = true; }
  void rest() { on = false; }
  bool next(Advert& out) {
    while (!packets.empty()) {
      const Packet p = packets.front();
      packets.pop_front();
      if (on && readAdvert(p.bytes.data(), p.rssiDbm, out)) return true;
    }
    return false;
  }
};
inline Listener& listener() { static Listener one; return one; }
}  // namespace ble
