// Works out which tags are near this reader, from how strongly their messages arrive.
// Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
#pragma once
#include <stdint.h>

namespace tags {

constexpr int kTags = 6;
constexpr uint32_t kGoneAfter = 180000;  // no word for this long: the tag is out of reach, or its battery is flat
constexpr uint32_t kSampleEvery = 2000;  // busy tags send ten times a second: one value in two seconds is enough
constexpr int kLeaveBelow = 6;           // dB. A tag at the limit must not come and go all the time

// How strongly one tag is heard. Single values jump by 10 dB and more when somebody walks past, so
// this gives the middle one of the last nine.
class Signal {
 public:
  void hear(int dbm, uint32_t now) {
    if (count_ > 0 && now - startedAt_ < kSampleEvery) {
      int& last = values_[(next_ + kKept - 1) % kKept];
      if (dbm > last) last = dbm;
    } else {
      values_[next_] = dbm;
      next_ = (next_ + 1) % kKept;
      if (count_ < kKept) count_++;
      startedAt_ = now;
    }
    heardAt_ = now;
  }
  void look(uint32_t now) {
    if (count_ > 0 && now - heardAt_ >= kGoneAfter) forget();
  }
  void forget() { count_ = next_ = 0; }
  bool heard() const { return count_ > 0; }
  int dbm() const {
    int sorted[kKept];
    for (int i = 0; i < count_; i++) {
      const int value = values_[(next_ + kKept - 1 - i) % kKept];
      int at = i;
      for (; at > 0 && sorted[at - 1] > value; at--) sorted[at] = sorted[at - 1];
      sorted[at] = value;
    }
    return count_ ? sorted[count_ / 2] : -127;
  }

 private:
  static constexpr int kKept = 9;
  int values_[kKept] = {};
  int count_ = 0, next_ = 0;
  uint32_t startedAt_ = 0, heardAt_ = 0;
};

// The six tags that this reader looks for.
class Room {
 public:
  // Number 0 is an empty place. A place that gets another tag starts afresh.
  void lookFor(int place, uint32_t number) {
    if (numbers_[place] == number) return;
    numbers_[place] = number;
    signals_[place].forget();
    here_ &= ~(1u << place);
  }
  void hear(uint32_t number, int dbm, uint32_t now) {
    if (number == 0) return;
    for (int i = 0; i < kTags; i++) if (numbers_[i] == number) signals_[i].hear(dbm, now);
  }
  // limitDbm: a tag that is heard at least this strongly counts as being in the room.
  void look(uint32_t now, int limitDbm) {
    for (int i = 0; i < kTags; i++) {
      signals_[i].look(now);
      const uint8_t bit = 1u << i;
      const int needed = here_ & bit ? limitDbm - kLeaveBelow : limitDbm;
      if (signals_[i].heard() && signals_[i].dbm() >= needed) here_ |= bit;
      else here_ &= ~bit;
    }
  }
  void forgetAll() {
    for (Signal& s : signals_) s.forget();
    here_ = 0;
  }
  bool heard(int place) const { return signals_[place].heard(); }
  int dbm(int place) const { return signals_[place].dbm(); }
  uint8_t here() const { return here_; }  // one bit for each place

 private:
  uint32_t numbers_[kTags] = {};
  Signal signals_[kTags];
  uint8_t here_ = 0;
};

// Finds the tag that somebody holds against the reader.
class Finder {
 public:
  enum Result : uint8_t { kBusy, kFound, kNothingNear, kTwoNear, kChangesAddress };
  static constexpr uint32_t kListenFor = 12000;  // some tags send only every ten seconds
  static constexpr int kClearlyNearer = 8;       // dB between the nearest and the next one

  void start(uint32_t now) {
    count_ = 0;
    startedAt_ = now;
  }
  void hear(uint32_t number, bool fixedAddress, int dbm, int closeDbm) {
    if (dbm < closeDbm - kClearlyNearer) return;
    for (int i = 0; i < count_; i++) {
      if (found_[i].number != number) continue;
      if (dbm > found_[i].dbm) found_[i].dbm = dbm;
      return;
    }
    if (count_ < kMost) found_[count_++] = {number, dbm, fixedAddress};
  }
  Result result(uint32_t now, int closeDbm, uint32_t& number) const {
    if (now - startedAt_ < kListenFor) return kBusy;
    const Candidate* best = nullptr;
    for (int i = 0; i < count_; i++) if (!best || found_[i].dbm > best->dbm) best = &found_[i];
    if (!best || best->dbm < closeDbm) return kNothingNear;
    for (int i = 0; i < count_; i++) if (&found_[i] != best && found_[i].dbm > best->dbm - kClearlyNearer) return kTwoNear;
    if (!best->fixedAddress || best->number == 0) return kChangesAddress;
    number = best->number;
    return kFound;
  }

 private:
  static constexpr int kMost = 16;
  struct Candidate {
    uint32_t number;
    int dbm;
    bool fixedAddress;
  };
  Candidate found_[kMost] = {};
  int count_ = 0;
  uint32_t startedAt_ = 0;
};

// A value that counts only after it has stayed the same for a while.
template <typename T>
class Steady {
 public:
  Steady(T first, uint32_t forMs) : value_(first), next_(first), forMs_(forMs) {}
  T look(T is, uint32_t now) {
    if (is != next_) {
      next_ = is;
      since_ = now;
    }
    if (next_ != value_ && now - since_ >= forMs_) value_ = next_;
    return value_;
  }

 private:
  T value_, next_;
  uint32_t forMs_, since_ = 0;
};

}  // namespace tags
