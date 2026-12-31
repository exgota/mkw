#pragma once

#include <system/GhostFile.hpp>

extern "C" void* __vt__Q26System4Time[];

namespace System {

// The same as Time, but without a destructor, so that it can stay in registers. The real class would
// also put a copy of its virtual table into each file that uses this one.
struct TimeValue {
    TimeValue() : mTable(__vt__Q26System4Time), mIsValid(false) {
        mMinutes = 0;
        mSeconds = 0;
        mMilliseconds = 0;
    }
    bool isValid() const { return mIsValid; }
    void operator=(const TimeValue& other) {
        mMinutes = other.mMinutes;
        mSeconds = other.mSeconds;
        mMilliseconds = other.mMilliseconds;
        mIsValid = other.mIsValid;
    }

    void set(u16 minutes, u8 seconds, u16 milliseconds) {
        mIsValid = true;
        mMinutes = minutes;
        mSeconds = seconds;
        mMilliseconds = milliseconds;
    }

    u32 toMilliseconds() const { return (mMinutes * 60 + mSeconds) * 1000 + mMilliseconds; }

    // An invalid time counts as slower than any valid one.
    bool operator<(const TimeValue& other) const {
        if (!mIsValid) {
            return false;
        }
        if (!other.mIsValid) {
            return true;
        }
        if (mMinutes < other.mMinutes) {
            return true;
        }
        if (mMinutes == other.mMinutes) {
            if (mSeconds < other.mSeconds) {
                return true;
            }
            if (mSeconds == other.mSeconds && mMilliseconds < other.mMilliseconds) {
                return true;
            }
        }
        return false;
    }

    Time& asTime() { return reinterpret_cast<Time&>(*this); }
    const Time& asTime() const { return reinterpret_cast<const Time&>(*this); }

    const void* mTable; // 0x0
    u16 mMinutes;       // 0x4
    u8 mSeconds;        // 0x6
    u16 mMilliseconds;  // 0x8
    bool mIsValid;      // 0xa
};

// The time of a competition record in the save file. It has to be a class of its own to match.
struct RecordTime : public TimeValue {};

} // namespace System
