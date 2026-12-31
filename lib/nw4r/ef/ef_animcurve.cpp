#include <nw4r/ef.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

#include <cmath>

namespace nw4r {
namespace ef {

u8 AnimCurveBitCountTable[256] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8,
};

u8 AnimCurveMsbMaskTable[256] = {
    0x00, 0x01, 0x02, 0x02, 0x04, 0x04, 0x04, 0x04,
    0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
};

struct AnimCurveTextureData {
    u8 wrap;    // at 0x0
    u8 reverse; // at 0x1
    u16 texIdx; // at 0x2
};

struct AnimCurveTextureRandomData {
    u8 wrap;        // at 0x0
    u8 reverse;     // at 0x1
    u16 texIdx;     // at 0x2
    u8 reverseMode; // at 0x4
    u8 padding[3];  // at 0x5
};

struct AnimCurveChildData {
    EmitterInheritSetting inheritSetting; // at 0x0 (size 0xA)
    u16 nameIdx;                          // at 0xA
};

void AnimCurveExecuteU8Baked(u8* pCmdList, u8* pTarget, u32 origTick, u32 life);
void AnimCurveExecuteF32Baked(u8* pCmdList, f32* pTarget, u32 origTick, u32 life);
void AnimCurveExecuteChildCreate(u8* pKey, u16 seed,
                                 const AnimCurveHeader* pHeader,
                                 const AnimCurveNameTable* pNameTable,
                                 const AnimCurveRandomTable* pRandomTable,
                                 Particle* pParticle, u32 div);

inline u32 AnimCurveRandomInit(u32 objectSeed, u32 keySeed, u32 keyIdx,
                               u32 keyDiv) {
    union {
        u32 whole;
        u8 part[4];
    } result;

    result.whole = objectSeed * 0x3F81F635 + keySeed * 0x30A74193 +
                   keyIdx * 0x371097E7 + keyDiv * 0x7B929 + 0x4BF53;

    result.part[2] ^= result.part[3];
    result.part[1] ^= result.part[2];
    result.part[0] ^= result.part[1];

    return result.whole;
}

inline void getAnimHeaders(u8* header, AnimCurveHeader** pHeader,
                           AnimCurveKey** pKey, AnimCurveRandom** pRandom,
                           AnimCurveRandomTable** pRandomTable,
                           AnimCurveNameTable** pNameTable) {
    *pHeader = reinterpret_cast<AnimCurveHeader*>(header);
    *pKey = reinterpret_cast<AnimCurveKey*>(reinterpret_cast<u8*>(*pHeader) +
                                            sizeof(AnimCurveHeader));
    *pRandom = reinterpret_cast<AnimCurveRandom*>(reinterpret_cast<u8*>(*pKey) +
                                                  (*pHeader)->keyTable);
    *pRandomTable = reinterpret_cast<AnimCurveRandomTable*>(
        reinterpret_cast<u8*>(*pRandom) + (*pHeader)->rangeTable);
    *pNameTable = reinterpret_cast<AnimCurveNameTable*>(
        reinterpret_cast<u8*>(*pRandomTable) + (*pHeader)->randomTable);
}

inline void calcTick(u32 life, const AnimCurveHeader* pHeader, u32 origTick,
                     u16* pTick, f32* pTickF32, u32* pDiv) {
    *pDiv = 0;

    if (pHeader->frameLength <= 1) {
        *pTick = 0;
        *pTickF32 = 0.0f;
        *pDiv = origTick;
        return;
    }

    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
        pHeader->loopCount <= 1) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (origTick >= pHeader->frameLength - 1) {
                *pTick = pHeader->frameLength - 1;
            } else {
                *pTick = origTick;
            }
            *pTickF32 = *pTick;
            return;
        }
        if (life == 1) {
            *pTickF32 = pHeader->frameLength - 1;
        } else {
            *pTickF32 = static_cast<f32>(origTick) *
                        (static_cast<f32>(pHeader->frameLength - 1) / (life - 1));
            if (*pTickF32 > pHeader->frameLength - 1) {
                *pTickF32 = pHeader->frameLength - 1;
            }
        }
        *pTick = *pTickF32;
    } else {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            u32 div = origTick / (pHeader->frameLength - 1);
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                    div >= pHeader->loopCount) {
                    *pTick = pHeader->frameLength - 1;
                    *pDiv = static_cast<u8>(pHeader->loopCount - 1);
                } else {
                    *pTick = origTick - div * (pHeader->frameLength - 1);
                    *pDiv = div;
                }
            } else {
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                    div >= pHeader->loopCount) {
                    if (pHeader->loopCount % 2 == 0) {
                        *pTick = 0;
                    } else {
                        *pTick = pHeader->frameLength - 1;
                    }
                    *pDiv = static_cast<u8>(pHeader->loopCount - 1);
                } else if (div % 2 == 0) {
                    *pTick = origTick - div * (pHeader->frameLength - 1);
                    *pDiv = div;
                } else {
                    *pTick = (pHeader->frameLength - 1) * (div + 1) - origTick;
                    *pDiv = div;
                }
            }
            *pTickF32 = *pTick;
        } else if (origTick >= life - 1) {
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN) ||
                pHeader->loopCount % 2 != 0) {
                *pTick = pHeader->frameLength - 1;
            } else {
                *pTick = 0;
            }
            *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            *pTickF32 = *pTick;
        } else {
            f32 rate = pHeader->loopCount *
                       (static_cast<f32>(pHeader->frameLength - 1) / (life - 1));
            u32 div = origTick * rate / (pHeader->frameLength - 1);
            *pDiv = div;
            f32 pos = origTick * rate - div * (pHeader->frameLength - 1);
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                *pTickF32 = pos;
            } else if (div % 2 == 0) {
                *pTickF32 = pos;
            } else {
                *pTickF32 = (pHeader->frameLength - 1) - pos;
            }
            *pTick = *pTickF32;
        }
    }
}

inline void calcTickInt(u32 life, const AnimCurveHeader* pHeader, u32 origTick,
                        u16* pTick, u32* pDiv) {
    *pDiv = 0;

    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
        pHeader->loopCount <= 1) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (origTick >= pHeader->frameLength) {
                *pTick = pHeader->frameLength;
            } else {
                *pTick = origTick;
            }
        } else {
            *pTick = pHeader->frameLength * origTick / life;
        }
    } else if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (pHeader->frameLength <= 1 ||
            !(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            u32 div = origTick / pHeader->frameLength;
            *pDiv = div;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                div >= pHeader->loopCount) {
                *pTick = pHeader->frameLength;
                *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            } else {
                *pTick = origTick - div * pHeader->frameLength;
            }
        } else {
            u32 div = origTick / (pHeader->frameLength - 1);
            *pDiv = div;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                div >= pHeader->loopCount) {
                if (pHeader->loopCount % 2 == 0) {
                    *pTick = 0;
                } else {
                    *pTick = pHeader->frameLength - 1;
                }
                *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            } else if (div % 2 == 0) {
                *pTick = origTick - div * (pHeader->frameLength - 1);
            } else {
                *pTick = (pHeader->frameLength - 1) -
                         (origTick - div * (pHeader->frameLength - 1));
            }
        }
    } else if (origTick >= life) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN) ||
            pHeader->loopCount % 2 != 0) {
            *pTick = pHeader->frameLength;
        } else {
            *pTick = 0;
        }
        *pDiv = static_cast<u8>(pHeader->loopCount - 1);
    } else if (pHeader->frameLength <= 1 ||
               !(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 rate = pHeader->loopCount *
                   (static_cast<f32>(pHeader->frameLength) / life);
        u32 div = origTick * rate / pHeader->frameLength;
        *pDiv = div;
        f32 pos = origTick * rate - div * pHeader->frameLength;
        *pTick = static_cast<u16>(pos);
    } else {
        f32 rate = (static_cast<f32>(pHeader->frameLength - 1) *
                        pHeader->loopCount +
                    1.0f) /
                   life;
        u32 total = static_cast<u32>(origTick * rate);
        u32 div = total / (pHeader->frameLength - 1);
        *pDiv = div;
        if (div >= pHeader->loopCount) {
            if (pHeader->loopCount % 2 == 0) {
                *pTick = 0;
            } else {
                *pTick = pHeader->frameLength - 1;
            }
            *pDiv = static_cast<u8>(pHeader->loopCount - 1);
        } else if (div % 2 == 0) {
            *pTick = total - div * (pHeader->frameLength - 1);
        } else {
            *pTick = (pHeader->frameLength - 1) * (div + 1) - total;
        }
    }
}

inline void calcTickInt(u32 life, const AnimCurveHeader* pHeader, u32 origTick,
                        u16* pTick, f32* pTickF32, u32* pDiv) {
    *pDiv = 0;

    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
        pHeader->loopCount <= 1) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (origTick >= pHeader->frameLength) {
                *pTick = pHeader->frameLength;
            } else {
                *pTick = origTick;
            }
        } else {
            *pTick = pHeader->frameLength * origTick / life;
        }
    } else if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (pHeader->frameLength <= 1 ||
            !(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            u32 div = origTick / pHeader->frameLength;
            *pDiv = div;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                div >= pHeader->loopCount) {
                *pTick = pHeader->frameLength;
                *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            } else {
                *pTick = origTick - div * pHeader->frameLength;
            }
        } else {
            u32 div = origTick / (pHeader->frameLength - 1);
            *pDiv = div;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                div >= pHeader->loopCount) {
                if (pHeader->loopCount % 2 == 0) {
                    *pTick = 0;
                } else {
                    *pTick = pHeader->frameLength - 1;
                }
                *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            } else if (div % 2 == 0) {
                *pTick = origTick - div * (pHeader->frameLength - 1);
            } else {
                *pTick = (pHeader->frameLength - 1) -
                         (origTick - div * (pHeader->frameLength - 1));
            }
        }
    } else if (origTick >= life) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN) ||
            pHeader->loopCount % 2 != 0) {
            *pTick = pHeader->frameLength;
        } else {
            *pTick = 0;
        }
        *pDiv = static_cast<u8>(pHeader->loopCount - 1);
    } else if (pHeader->frameLength <= 1 ||
               !(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 rate = pHeader->loopCount *
                   (static_cast<f32>(pHeader->frameLength) / life);
        u32 div = origTick * rate / pHeader->frameLength;
        *pDiv = div;
        f32 pos = origTick * rate - div * pHeader->frameLength;
        *pTick = static_cast<u16>(pos);
    } else {
        f32 rate = (static_cast<f32>(pHeader->frameLength - 1) *
                        pHeader->loopCount +
                    1.0f) /
                   life;
        u32 total = static_cast<u32>(origTick * rate);
        u32 div = total / (pHeader->frameLength - 1);
        *pDiv = div;
        if (div >= pHeader->loopCount) {
            if (pHeader->loopCount % 2 == 0) {
                *pTick = 0;
            } else {
                *pTick = pHeader->frameLength - 1;
            }
            *pDiv = static_cast<u8>(pHeader->loopCount - 1);
        } else if (div % 2 == 0) {
            *pTick = total - div * (pHeader->frameLength - 1);
        } else {
            *pTick = (pHeader->frameLength - 1) * (div + 1) - total;
        }
    }
    *pTickF32 = *pTick;
}

inline void calcTickInt(u32 life, const AnimCurveHeader* pHeader, u32 origTick,
                        u16* pTick, f32* pTickF32, u32* pDiv, bool& rEndTurn) {
    *pDiv = 0;
    rEndTurn = false;

    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
        pHeader->loopCount <= 1) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (origTick >= pHeader->frameLength) {
                *pTick = pHeader->frameLength;
            } else {
                *pTick = origTick;
            }
        } else {
            *pTick = pHeader->frameLength * origTick / life;
        }
    } else if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
        if (pHeader->frameLength <= 1 ||
            !(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            u32 div = origTick / pHeader->frameLength;
            *pDiv = div;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                div >= pHeader->loopCount) {
                *pTick = pHeader->frameLength;
                *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            } else {
                *pTick = origTick - div * pHeader->frameLength;
            }
        } else {
            u32 div = origTick / (pHeader->frameLength - 1);
            *pDiv = div;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                div >= pHeader->loopCount) {
                if (pHeader->loopCount % 2 == 0) {
                    if (div == pHeader->loopCount &&
                        origTick % (pHeader->frameLength - 1) == 0) {
                        rEndTurn = true;
                    }
                    *pTick = 0;
                } else {
                    *pTick = pHeader->frameLength - 1;
                }
                *pDiv = static_cast<u8>(pHeader->loopCount - 1);
            } else if (div % 2 == 0) {
                *pTick = origTick - div * (pHeader->frameLength - 1);
            } else {
                *pTick = (pHeader->frameLength - 1) -
                         (origTick - div * (pHeader->frameLength - 1));
            }
        }
    } else if (origTick >= life) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN) ||
            pHeader->loopCount % 2 != 0) {
            *pTick = pHeader->frameLength;
        } else {
            *pTick = 0;
        }
        *pDiv = static_cast<u8>(pHeader->loopCount - 1);
    } else if (pHeader->frameLength <= 1 ||
               !(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        f32 rate = pHeader->loopCount *
                   (static_cast<f32>(pHeader->frameLength) / life);
        u32 div = origTick * rate / pHeader->frameLength;
        *pDiv = div;
        f32 pos = origTick * rate - div * pHeader->frameLength;
        *pTick = static_cast<u16>(pos);
    } else {
        f32 rate = (static_cast<f32>(pHeader->frameLength - 1) *
                        pHeader->loopCount +
                    1.0f) /
                   life;
        u32 total = static_cast<u32>(origTick * rate);
        u32 div = total / (pHeader->frameLength - 1);
        *pDiv = div;
        if (div >= pHeader->loopCount) {
            if (pHeader->loopCount % 2 == 0) {
                if (origTick == life - 1) {
                    rEndTurn = true;
                }
                *pTick = 0;
            } else {
                *pTick = pHeader->frameLength - 1;
            }
            *pDiv = static_cast<u8>(pHeader->loopCount - 1);
        } else if (div % 2 == 0) {
            *pTick = total - div * (pHeader->frameLength - 1);
        } else {
            *pTick = (pHeader->frameLength - 1) * (div + 1) - total;
        }
    }
    *pTickF32 = *pTick;
}

// Keep the interpolation constants together after the tick conversion constants.
extern const f32 frameEpsilon;
extern const f32 fixedPointScale;
extern const f32 hermiteThree;
extern const f32 hermiteNegativeTwo;
extern const f32 hermiteTwo;
extern const f32 hermiteSlope;
extern const f32 maxChannel;

inline void searchKey(int& rFrameIdx, bool& rOnKey, u16& rLoFrame, u16& rHiFrame,
                      int tick, f32 tickF32, u8* ptrBase, int framesize,
                      int start, int end) {
    int lo = start;
    int hi = end;
    int md = (start + end) / 2;
    bool isInt = std::fabsf(tick - tickF32) < frameEpsilon;

    rLoFrame = *reinterpret_cast<u16*>(ptrBase + lo * framesize);
    if (tick < rLoFrame) {
        rFrameIdx = lo;
        rOnKey = true;
        return;
    }
    if (tick == rLoFrame) {
        rFrameIdx = lo;
        if (lo == end) {
            rOnKey = true;
        } else {
            rOnKey = isInt;
            if (!rOnKey) {
                rHiFrame = *reinterpret_cast<u16*>(ptrBase + (lo + 1) * framesize);
            }
        }
        return;
    }
    rHiFrame = *reinterpret_cast<u16*>(ptrBase + hi * framesize);
    if (rHiFrame <= tick) {
        rFrameIdx = hi;
        rOnKey = true;
        return;
    }
    u16 mdFrame = *reinterpret_cast<u16*>(ptrBase + md * framesize);
    while (lo < md) {
        if (tick == mdFrame) {
            rFrameIdx = md;
            rOnKey = isInt;
            if (!rOnKey) {
                rLoFrame = mdFrame;
                rHiFrame = *reinterpret_cast<u16*>(
                    ptrBase + (rFrameIdx + 1) * framesize);
            }
            return;
        }
        if (mdFrame < tick) {
            lo = md;
            rLoFrame = mdFrame;
        } else {
            hi = md;
            rHiFrame = mdFrame;
        }
        md = (lo + hi) / 2;
        mdFrame = *reinterpret_cast<u16*>(ptrBase + md * framesize);
    }
    rFrameIdx = lo;
    rOnKey = false;
}

inline int searchKeySimple(u8* ptrBase, int framesize, int count, int tick,
                           bool isStart) {
    int hi = count - 1;
    int lo = 0;
    int md = (lo + hi) / 2;

    u16 loFrame = *reinterpret_cast<u16*>(ptrBase);
    if (tick < loFrame || (tick == loFrame && isStart)) {
        return lo;
    }
    u16 hiFrame = *reinterpret_cast<u16*>(ptrBase + hi * framesize);
    if (hiFrame < tick || (tick == hiFrame && !isStart)) {
        return hi;
    }
    u16 mdFrame = *reinterpret_cast<u16*>(ptrBase + md * framesize);
    while (lo < md) {
        if (tick == mdFrame) {
            if (isStart) {
                hi = md;
            } else {
                lo = md;
            }
        } else {
            if (mdFrame < tick) {
                lo = md;
            }
            if (mdFrame >= tick) {
                hi = md;
            }
        }
        md = (lo + hi) / 2;
        mdFrame = *reinterpret_cast<u16*>(ptrBase + md * framesize);
    }
    return lo;
}

inline void CalcTurnDiv(const AnimCurveHeader* pHeader, const AnimCurveKey* pKey,
                        int frameIdx, u32* pDivL, u32* pDivH) {
    *pDivH = *pDivL;
    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
        return;
    }
    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
        pHeader->loopCount <= 1) {
        return;
    }
    if (*pDivL % 2 == 0 && frameIdx + 1 >= pKey->count - 1 &&
        ((pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) ||
         *pDivL < static_cast<u32>(pHeader->loopCount - 1))) {
        ++*pDivH;
    }
    if (*pDivL % 2 != 0 && frameIdx == 0 && *pDivL > 0) {
        ++*pDivL;
    }
}

inline u8 AnimCurveInterpHermiteU8(u32 posF, u8 valL, u8 valH, u8 type) {
    switch (type & 0x3) {
    case 0: {
        return valL + (posF * (valH - valL) >> 0x10);
    }
    case 1: {
        f32 p = posF;
        p = p / fixedPointScale;
        if (type == 1) {
            return valL + (hermiteThree - hermiteTwo * p) *
                              (valH - valL) * p * p;
        }
        f32 p1 = !((type >> 2) & 1) ? 0.0f : hermiteSlope;
        f32 p2 = !((type >> 3) & 1) ? 0.0f : hermiteSlope;
        f32 result =
            valL + (valH - valL) * p *
                       ((p2 + p1 - hermiteTwo) * p * p +
                        (hermiteNegativeTwo * p2 - p1 + hermiteThree) * p + p2);
        if (result < 0) {
            return 0;
        }
        if (result > maxChannel) {
            return 0xFF;
        }
        return result;
    }
    case 2: {
        return valL;
    }
    }
    return 0;
}

inline f32 AnimCurveInterpHermiteF32(f32 p, f32 valL, f32 valH, u8 type) {
    switch (type & 0x3) {
    case 0: {
        return valL + (valH - valL) * p;
    }
    case 1: {
        if (type == 1) {
            return valL + (hermiteThree - hermiteTwo * p) *
                              (valH - valL) * p * p;
        }
        f32 p2 = !((type >> 3) & 1) ? 0.0f : hermiteSlope;
        f32 p1 = !((type >> 2) & 1) ? 0.0f : hermiteSlope;
        return valL + (valH - valL) * p *
                          ((p2 + p1 - hermiteTwo) * p * p +
                           (hermiteNegativeTwo * p2 - p1 + hermiteThree) * p + p2);
    }
    case 2: {
        return valL;
    }
    }
    return 0.0f;
}

inline u16 calcTickBaked(u32 life, const AnimCurveHeader* pHeader,
                         u32 origTick) {
    u16 tick;
    if (pHeader->frameLength <= 1) {
        tick = 0;
    } else if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
               pHeader->loopCount <= 1) {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (origTick >= pHeader->frameLength - 1) {
                tick = pHeader->frameLength - 1;
            } else {
                tick = origTick;
            }
        } else if (life == 1) {
            tick = pHeader->frameLength - 1;
        } else {
            f32 tickF32 = static_cast<f32>(origTick) *
                          (static_cast<f32>(pHeader->frameLength - 1) / (life - 1));
            if (tickF32 > pHeader->frameLength - 1) {
                tickF32 = pHeader->frameLength - 1;
            }
            tick = tickF32;
        }
    } else {
        if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            u32 len = pHeader->frameLength - 1;
            u32 div = origTick / len;
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                    div >= pHeader->loopCount) {
                    tick = len;
                } else {
                    tick = origTick - div * len;
                }
            } else {
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) &&
                    div >= pHeader->loopCount) {
                    if (pHeader->loopCount % 2 == 0) {
                        tick = 0;
                    } else {
                        tick = len;
                    }
                } else if (div % 2 == 0) {
                    tick = origTick - div * len;
                } else {
                    tick = len * (div + 1) - origTick;
                }
            }
        } else if (origTick >= life - 1) {
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN) ||
                pHeader->loopCount % 2 != 0) {
                tick = pHeader->frameLength - 1;
            } else {
                tick = 0;
            }
        } else {
            f32 rate = pHeader->loopCount *
                       (static_cast<f32>(pHeader->frameLength - 1) / (life - 1));
            u32 div = origTick * rate / (pHeader->frameLength - 1);
            f32 pos = origTick * rate - div * (pHeader->frameLength - 1);
            if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                tick = pos;
            } else if (div % 2 == 0) {
                tick = pos;
            } else {
                tick = (pHeader->frameLength - 1) - pos;
            }
        }
    }
    return tick;
}

void AnimCurveExecuteU8(u8* pCmdList, u8* pTarget, u32 origTick, u16 seed,
                        u32 life) {
    if (pCmdList[0] == NW4R_EF_MAGIC_ANIMBAKED) {
        AnimCurveExecuteU8Baked(pCmdList, pTarget, origTick, life);
        return;
    }

    u8 enableFlag = pCmdList[3];
    u8 maxMask = AnimCurveMsbMaskTable[enableFlag];
    u32 i = AnimCurveBitCountTable[enableFlag];
    if (i == 0) {
        return;
    }

    int framesize = (i + 0xC + 1) & ~0x1;

    AnimCurveHeader* pHeader;
    AnimCurveKey* pKey;
    AnimCurveRandom* pRandom;
    AnimCurveRandomTable* pRandomTable;
    AnimCurveNameTable* pNameTable;
    getAnimHeaders(pCmdList, &pHeader, &pKey, &pRandom, &pRandomTable,
                   &pNameTable);

    const int RNDRANGE_SIZE = i * 2;
    const int RNDSET_SIZE = i * 2;

    f32 tickF32;
    u16 tick;
    u32 divL;
    calcTick(life, pHeader, origTick, &tick, &tickF32, &divL);
    u32 divH = divL;
    u8* ptrBase = pKey->datas;
    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, pKey->count - 1);

    if (onKey) {
        u8* ptrFixed = ptrBase + frameIdx * framesize + 0xC;
        if (!*(ptrFixed - 0xC + 0x2)) {
            for (u16 mask = 1; mask <= maxMask; pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    *pTarget = *ptrFixed++;
                }
            }
        } else {
            u16 randIdx = *reinterpret_cast<u16*>(ptrFixed);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            u8* tbl;
            int val;
            if (!(*(ptrFixed - 0xC + 0x2) & 2)) {
                tbl = pRandom->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tbl = pRandomTable->datas +
                      (rand >> 0x10) % pRandomTable->count * RNDSET_SIZE;
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    val = *tbl++;
                    val += *tbl++ * static_cast<s16>(rand >> 0x10) / 0x8000;
                    if (val < 0) {
                        val = 0;
                    }
                    if (val > 0xFF) {
                        val = 0xFF;
                    }
                    *pTarget = val;
                }
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }
            }
        }
    } else {
        CalcTurnDiv(pHeader, pKey, frameIdx, &divL, &divH);
        u32 posF = (tickF32 - loFrame) * fixedPointScale;
        posF /= hiFrame - loFrame;
        u8* ptrL = ptrBase + frameIdx * framesize + 0xC;
        u8* ptrH = ptrBase + (frameIdx + 1) * framesize + 0xC;
        u8* pType = ptrBase + frameIdx * framesize + 0x4;
        bool isRandL = *(ptrL - 0xC + 0x2);
        bool isRandH = *(ptrH - 0xC + 0x2);
        if (!isRandL && !isRandH) {
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    if (*ptrL == *ptrH) {
                        *pTarget = *ptrL;
                    } else {
                        *pTarget =
                            AnimCurveInterpHermiteU8(posF, *ptrL, *ptrH, *pType);
                    }
                    ptrL++;
                    ptrH++;
                }
            }
        } else if (isRandL && !isRandH) {
            u16 randIdx = *reinterpret_cast<u16*>(ptrL);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            u8* tbl;
            int val;
            if (!(*(ptrL - 0xC + 0x2) & 2)) {
                tbl = pRandom->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tbl = pRandomTable->datas +
                      (rand >> 0x10) % pRandomTable->count * RNDSET_SIZE;
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    val = *tbl++;
                    val += *tbl++ * static_cast<s16>(rand >> 0x10) / 0x8000;
                    if (val < 0) {
                        val = 0;
                    }
                    if (val > 0xFF) {
                        val = 0xFF;
                    }
                    *pTarget = AnimCurveInterpHermiteU8(posF, val, *ptrH, *pType);
                    ptrL++;
                    ptrH++;
                }
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }
            }
        } else if (!isRandL && isRandH) {
            u16 randIdx = *reinterpret_cast<u16*>(ptrH);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divH);
            u8* tbl;
            int val;
            if (!(*(ptrH - 0xC + 0x2) & 2)) {
                tbl = pRandom->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tbl = pRandomTable->datas +
                      (rand >> 0x10) % pRandomTable->count * RNDSET_SIZE;
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    val = *tbl++;
                    val += *tbl++ * static_cast<s16>(rand >> 0x10) / 0x8000;
                    if (val < 0) {
                        val = 0;
                    }
                    if (val > 0xFF) {
                        val = 0xFF;
                    }
                    *pTarget = AnimCurveInterpHermiteU8(posF, *ptrL, val, *pType);
                    ptrL++;
                    ptrH++;
                }
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }
            }
        } else {
            u16 randIdx;
            randIdx = *reinterpret_cast<u16*>(ptrL);
            u32 randL = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            u8* tblL;
            if (!(*(ptrL - 0xC + 0x2) & 2)) {
                tblL = pRandom->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tblL = pRandomTable->datas +
                       (randL >> 0x10) % pRandomTable->count * RNDSET_SIZE;
                randL = RANDOM_NEXT(randL);
            }
            randIdx = *reinterpret_cast<u16*>(ptrH);
            u32 randH = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divH);
            u8* tblH;
            if (!(*(ptrH - 0xC + 0x2) & 2)) {
                tblH = pRandom->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tblH = pRandomTable->datas +
                       (randH >> 0x10) % pRandomTable->count * RNDSET_SIZE;
                randH = RANDOM_NEXT(randH);
            }
            int valL;
            int valH;
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    valL = *tblL++;
                    valL += *tblL++ * static_cast<s16>(randL >> 0x10) / 0x8000;
                    if (valL < 0) {
                        valL = 0;
                    }
                    if (valL > 0xFF) {
                        valL = 0xFF;
                    }
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        randL = RANDOM_NEXT(randL);
                    }
                    valH = *tblH++;
                    valH += *tblH++ * static_cast<s16>(randH >> 0x10) / 0x8000;
                    if (valH < 0) {
                        valH = 0;
                    }
                    if (valH > 0xFF) {
                        valH = 0xFF;
                    }
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        randH = RANDOM_NEXT(randH);
                    }
                    *pTarget = AnimCurveInterpHermiteU8(posF, valL, valH, *pType);
                    ptrL++;
                    ptrH++;
                } else {
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        randL = RANDOM_NEXT(randL);
                        randH = RANDOM_NEXT(randH);
                    }
                }
            }
        }
    }
}

void AnimCurveExecuteF32(u8* pCmdList, f32* pTarget, u32 origTick, u16 seed,
                         u32 life) {
    if (pCmdList[0] == NW4R_EF_MAGIC_ANIMBAKED) {
        AnimCurveExecuteF32Baked(pCmdList, pTarget, origTick, life);
        return;
    }

    u8 enableFlag = pCmdList[3];
    AnimCurveHeader* pHeader;
    AnimCurveKey* pKey;
    AnimCurveRandom* pRandom;
    AnimCurveRandomTable* pRandomTable;
    AnimCurveNameTable* pNameTable;
    getAnimHeaders(pCmdList, &pHeader, &pKey, &pRandom, &pRandomTable,
                   &pNameTable);

    u32 divL;
    u32 divH;
    u16 tick;
    f32 tickF32;
    calcTick(static_cast<s32>(life), pHeader, origTick, &tick, &tickF32, &divL);

    u8 maxMask = AnimCurveMsbMaskTable[enableFlag];
    s32 i = AnimCurveBitCountTable[enableFlag];
    if (i == 0) {
        return;
    }

    int framesize = i * 4 + 0xC;
    const int RNDRANGE_SIZE = i * 8;
    const int RNDSET_SIZE = i * 8;

    u8* ptrBase = pKey->datas;
    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, pKey->count - 1);

    if (onKey) {
        u8* ptrRaw = ptrBase + frameIdx * framesize + 0xC;
        if (!*(ptrRaw - 0xC + 0x2)) {
            f32* ptrFixed = reinterpret_cast<f32*>(ptrRaw);
            for (u16 mask = 1; mask <= maxMask; pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    *pTarget = *ptrFixed++;
                }
            }
        } else {
            u16 randIdx = *reinterpret_cast<u16*>(ptrRaw);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            f32* tbl;
            if (!(*(ptrRaw - 0xC + 0x2) & 2)) {
                tbl = reinterpret_cast<f32*>(pRandom->datas +
                                             randIdx * RNDRANGE_SIZE);
            } else {
                tbl = reinterpret_cast<f32*>(
                    pRandomTable->datas +
                    (rand >> 0x10) % pRandomTable->count * RNDSET_SIZE);
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    f32 base = *tbl++;
                    *pTarget = base + *tbl++ * static_cast<f32>(rand >> 0x10);
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        rand = RANDOM_NEXT(rand);
                    }
                }
            }
        }
    } else {
        CalcTurnDiv(pHeader, pKey, frameIdx, &divL, &divH);
        f32 valL;
        f32 posF = (tickF32 - loFrame) / (hiFrame - loFrame);
        u8* ptrLRaw = ptrBase + frameIdx * framesize + 0xC;
        u8* ptrHRaw = ptrBase + (frameIdx + 1) * framesize + 0xC;
        bool isRandL = *(ptrLRaw - 0xC + 0x2);
        bool isRandH = *(ptrHRaw - 0xC + 0x2);
        f32* ptrL = reinterpret_cast<f32*>(ptrLRaw);
        f32* ptrH = reinterpret_cast<f32*>(ptrHRaw);
        u8* pType = ptrBase + frameIdx * framesize + 0x4;
        if (!isRandL && !isRandH) {
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    f32 val;
                    if (*ptrL == *ptrH) {
                        val = *ptrL;
                    } else {
                        val = AnimCurveInterpHermiteF32(posF, *ptrL, *ptrH,
                                                        *pType);
                    }
                    *pTarget = val;
                    ptrL++;
                    ptrH++;
                }
            }
        } else if (isRandL && !isRandH) {
            u16 randIdx = *reinterpret_cast<u16*>(ptrLRaw);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            f32* tbl;
            if (!(*(ptrLRaw - 0xC + 0x2) & 2)) {
                tbl = reinterpret_cast<f32*>(pRandom->datas +
                                             randIdx * RNDRANGE_SIZE);
            } else {
                tbl = reinterpret_cast<f32*>(
                    pRandomTable->datas +
                    (rand >> 0x10) % pRandomTable->count * RNDSET_SIZE);
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    f32 base = *tbl++;
                    f32 val = base + *tbl++ * static_cast<f32>(rand >> 0x10);
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        rand = RANDOM_NEXT(rand);
                    }
                    *pTarget = AnimCurveInterpHermiteF32(posF, val, *ptrH, *pType);
                    ptrH++;
                }
            }
        } else if (!isRandL && isRandH) {
            u16 randIdx = *reinterpret_cast<u16*>(ptrHRaw);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divH);
            f32* tbl;
            if (!(*(ptrHRaw - 0xC + 0x2) & 2)) {
                tbl = reinterpret_cast<f32*>(pRandom->datas +
                                             randIdx * RNDRANGE_SIZE);
            } else {
                tbl = reinterpret_cast<f32*>(
                    pRandomTable->datas +
                    (rand >> 0x10) % pRandomTable->count * RNDSET_SIZE);
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    f32 base = *tbl++;
                    f32 val = base + *tbl++ * static_cast<f32>(rand >> 0x10);
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        rand = RANDOM_NEXT(rand);
                    }
                    *pTarget = AnimCurveInterpHermiteF32(posF, *ptrL, val, *pType);
                    ptrL++;
                }
            }
        } else {
            u16 randIdx;
            randIdx = *reinterpret_cast<u16*>(ptrLRaw);
            u32 randL = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            f32* tblL;
            if (!(*(ptrLRaw - 0xC + 0x2) & 2)) {
                tblL = reinterpret_cast<f32*>(pRandom->datas +
                                              randIdx * RNDRANGE_SIZE);
            } else {
                tblL = reinterpret_cast<f32*>(
                    pRandomTable->datas +
                    (randL >> 0x10) % pRandomTable->count * RNDSET_SIZE);
                randL = RANDOM_NEXT(randL);
            }
            randIdx = *reinterpret_cast<u16*>(ptrHRaw);
            u32 randH = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divH);
            f32* tblH;
            if (!(*(ptrHRaw - 0xC + 0x2) & 2)) {
                tblH = reinterpret_cast<f32*>(pRandom->datas +
                                              randIdx * RNDRANGE_SIZE);
            } else {
                tblH = reinterpret_cast<f32*>(
                    pRandomTable->datas +
                    (randH >> 0x10) % pRandomTable->count * RNDSET_SIZE);
                randH = RANDOM_NEXT(randH);
            }
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    f32 baseL = *tblL++;
                    valL = baseL + *tblL++ * static_cast<f32>(randL >> 0x10);
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        randL = RANDOM_NEXT(randL);
                    }
                    f32 baseH = *tblH++;
                    f32 valH = baseH + *tblH++ * static_cast<f32>(randH >> 0x10);
                    if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                        randH = RANDOM_NEXT(randH);
                    }
                    *pTarget = AnimCurveInterpHermiteF32(posF, valL, valH, *pType);
                }
            }
        }
    }
}

inline f32* getRandTbl(u8 flag, u16 randIdx, u32& rand,
                       AnimCurveRandom* pRandom,
                       AnimCurveRandomTable* pRandomTable, int rndSize) {
    f32* tbl;
    if (!(flag & 2)) {
        tbl = reinterpret_cast<f32*>(pRandom->datas + randIdx * rndSize);
    } else {
        tbl = reinterpret_cast<f32*>(
            pRandomTable->datas +
            (rand >> 0x10) % pRandomTable->count * rndSize);
        rand = RANDOM_NEXT(rand);
    }
    return tbl;
}

inline int calcRndSize(int rndOffset) {
    return rndOffset + 4;
}

inline void getIsRand(u8* ptr, bool& out) {
    out = *(ptr - 0xC + 0x2) != 0;
}

void AnimCurveExecuteRotate(u8* pCmdList, f32* pTarget, u32 origTick, u16 seed,
                            u32 life) {
    u8 enableFlag = pCmdList[3];
    AnimCurveHeader* pHeader;
    AnimCurveKey* pKey;
    AnimCurveRandom* pRandom;
    AnimCurveRandomTable* pRandomTable;
    AnimCurveNameTable* pNameTable;
    getAnimHeaders(pCmdList, &pHeader, &pKey, &pRandom, &pRandomTable,
                   &pNameTable);

    u32 divL;
    u32 divH;
    u16 tick;
    f32 tickF32;
    calcTick(static_cast<s32>(life), pHeader, origTick, &tick, &tickF32, &divL);

    u8 maxMask = AnimCurveMsbMaskTable[enableFlag];
    s32 i = AnimCurveBitCountTable[enableFlag];
    if (i == 0) {
        return;
    }

    int framesize = i * 4 + 0xC;
    int rndOffset = i * 8;
    const int RNDRANGE_SIZE = calcRndSize(rndOffset);

    u8* ptrBase = pKey->datas;
    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, pKey->count - 1);

    if (onKey) {
        u8* ptrRaw = ptrBase + frameIdx * framesize + 0xC;
        if (!*(ptrRaw - 0xC + 0x2)) {
            f32* ptrFixed = reinterpret_cast<f32*>(ptrRaw);
            for (u16 mask = 1; mask <= maxMask; pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    *pTarget = *ptrFixed++;
                }
            }
        } else {
            u16 randIdx = *reinterpret_cast<u16*>(ptrRaw);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            f32* tbl = getRandTbl(*(ptrRaw - 0xC + 0x2), randIdx, rand, pRandom,
                                  pRandomTable, RNDRANGE_SIZE);
            bool rev = false;
            if (reinterpret_cast<u8*>(tbl)[rndOffset]) {
                if (!(rand & 0x10000)) {
                    rev = true;
                }
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; mask <<= 1) {
                if (enableFlag & mask) {
                    f32 base = *tbl++;
                    f32 val = base + *tbl++ * static_cast<f32>(rand >> 0x10);
                    if (rev) {
                        val = -val;
                    }
                    *pTarget = val;
                }
                pTarget++;
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }
            }
        }
    } else {
        CalcTurnDiv(pHeader, pKey, frameIdx, &divL, &divH);
        f32 valL;
        f32 posF = (tickF32 - loFrame) / (hiFrame - loFrame);
        u8* ptrLRaw = ptrBase + frameIdx * framesize + 0xC;
        u8* ptrHRaw = ptrBase + (frameIdx + 1) * framesize + 0xC;
        bool isRandL;
        getIsRand(ptrLRaw, isRandL);
        bool isRandH = *(ptrHRaw - 0xC + 0x2);
        f32* ptrL = reinterpret_cast<f32*>(ptrLRaw);
        f32* ptrH = reinterpret_cast<f32*>(ptrHRaw);
        u8* pType = ptrBase + frameIdx * framesize + 0x4;
        if (!isRandL && !isRandH) {
            for (u16 mask = 1; mask <= maxMask; pType++, pTarget++, mask <<= 1) {
                if (enableFlag & mask) {
                    f32 val;
                    if (*ptrL == *ptrH) {
                        val = *ptrL;
                    } else {
                        val = AnimCurveInterpHermiteF32(posF, *ptrL, *ptrH,
                                                        *pType);
                    }
                    *pTarget = val;
                    ptrL++;
                    ptrH++;
                }
            }
        } else if (isRandL && !isRandH) {
            u16 randIdx = *reinterpret_cast<u16*>(ptrLRaw);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            f32* tbl = getRandTbl(*(ptrLRaw - 0xC + 0x2), randIdx, rand, pRandom,
                                  pRandomTable, RNDRANGE_SIZE);
            bool rev = false;
            if (reinterpret_cast<u8*>(tbl)[rndOffset]) {
                if (!(rand & 0x10000)) {
                    rev = true;
                }
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; mask <<= 1) {
                if (enableFlag & mask) {
                    f32 base = *tbl++;
                    f32 val = base + *tbl++ * static_cast<f32>(rand >> 0x10);
                    if (rev) {
                        val = -val;
                    }
                    *pTarget = AnimCurveInterpHermiteF32(posF, val, *ptrH, *pType);
                    ptrH++;
                }
                pType++;
                pTarget++;
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }
            }
        } else if (!isRandL && isRandH) {
            u16 randIdx = *reinterpret_cast<u16*>(ptrHRaw);
            u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divH);
            f32* tbl = getRandTbl(*(ptrHRaw - 0xC + 0x2), randIdx, rand, pRandom,
                                  pRandomTable, RNDRANGE_SIZE);
            bool rev = false;
            if (reinterpret_cast<u8*>(tbl)[rndOffset]) {
                if (!(rand & 0x10000)) {
                    rev = true;
                }
                rand = RANDOM_NEXT(rand);
            }
            for (u16 mask = 1; mask <= maxMask; mask <<= 1) {
                if (enableFlag & mask) {
                    f32 base = *tbl++;
                    f32 val = base + *tbl++ * static_cast<f32>(rand >> 0x10);
                    if (rev) {
                        val = -val;
                    }
                    *pTarget = AnimCurveInterpHermiteF32(posF, *ptrL, val, *pType);
                    ptrL++;
                }
                pType++;
                pTarget++;
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    rand = RANDOM_NEXT(rand);
                }
            }
        } else {
            u16 randIdx;
            randIdx = *reinterpret_cast<u16*>(ptrLRaw);
            u32 randL = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divL);
            f32* tblL = getRandTbl(*(ptrLRaw - 0xC + 0x2), randIdx, randL, pRandom,
                                   pRandomTable, RNDRANGE_SIZE);

            randIdx = *reinterpret_cast<u16*>(ptrHRaw);
            u32 randH = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, divH);
            f32* tblH = getRandTbl(*(ptrHRaw - 0xC + 0x2), randIdx, randH, pRandom,
                                   pRandomTable, RNDRANGE_SIZE);

            bool revL = false;
            if (reinterpret_cast<u8*>(tblL)[rndOffset]) {
                if (!(randL & 0x10000)) {
                    revL = true;
                }
                randL = RANDOM_NEXT(randL);
            }
            bool revH = false;
            if (reinterpret_cast<u8*>(tblH)[rndOffset]) {
                if (!(randH & 0x10000)) {
                    revH = true;
                }
                randH = RANDOM_NEXT(randH);
            }

            for (u16 mask = 1; mask <= maxMask; mask <<= 1) {
                if (enableFlag & mask) {
                    f32 baseL = *tblL++;
                    valL = baseL + *tblL++ * static_cast<f32>(randL >> 0x10);
                    if (revL) {
                        valL = -valL;
                    }
                    f32 baseH = *tblH++;
                    f32 valH = baseH + *tblH++ * static_cast<f32>(randH >> 0x10);
                    if (revH) {
                        valH = -valH;
                    }
                    *pTarget = AnimCurveInterpHermiteF32(posF, valL, valH, *pType);
                }
                pType++;
                pTarget++;
                if (!(pHeader->processFlag & AnimCurveHeader::PROC_FLAG_SYNC)) {
                    randL = RANDOM_NEXT(randL);
                    randH = RANDOM_NEXT(randH);
                }
            }
        }
    }
}

void AnimCurveExecuteTexture(u8* pCmdList, Particle* pParticle, u32 origTick,
                             u16 seed, u32 life) {
    AnimCurveHeader* pHeader;
    AnimCurveKey* pKey;
    AnimCurveRandom* pRandom;
    AnimCurveRandomTable* pRandomTable;
    AnimCurveNameTable* pNameTable;
    getAnimHeaders(pCmdList, &pHeader, &pKey, &pRandom, &pRandomTable,
                   &pNameTable);

    u16 tick;
    u32 div;
    calcTickInt(life, pHeader, origTick, &tick, &div);

    TextureData** ppTex;
    u32 layer;
    switch (pHeader->kindType) {
    case 0x68:
        ppTex = &pParticle->mParameter.mTexture[TEX_LAYER_1];
        layer = TEX_LAYER_1;
        break;
    case 0x6C:
        ppTex = &pParticle->mParameter.mTexture[TEX_LAYER_2];
        layer = TEX_LAYER_2;
        break;
    case 0x70:
        ppTex = &pParticle->mParameter.mTexture[TEX_LAYER_IND];
        layer = TEX_LAYER_IND;
        break;
    default:
        return;
    }

    u8* ptrBase = pKey->datas;
    int frameIdx = searchKeySimple(ptrBase, 0x10, pKey->count, tick, false);
    u8* ptrKey = ptrBase + frameIdx * 0x10;
    AnimCurveTextureData data;

    if (!ptrKey[2]) {
        const AnimCurveTextureData* pData =
            reinterpret_cast<const AnimCurveTextureData*>(ptrKey + 0xC);
        data.wrap = pData->wrap;
        data.reverse = pData->reverse;
        data.texIdx = pData->texIdx;
    } else {
        u16 randIdx = *reinterpret_cast<u16*>(ptrKey + 0xC);
        u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, div);
        if (!(ptrKey[2] & 2)) {
            const AnimCurveTextureRandomData* pData =
                reinterpret_cast<const AnimCurveTextureRandomData*>(
                    pRandom->datas + randIdx * 8);
            data.wrap = pData->wrap;
            data.reverse = pData->reverse;
            data.texIdx = pData->texIdx;
            switch (pData->reverseMode) {
            case 1:
                data.reverse = (data.reverse & 2) | ((rand >> 0x10) & 1);
                break;
            case 2:
                data.reverse = (data.reverse & 1) | ((rand >> 0x10) & 2);
                break;
            case 3:
                data.reverse = (rand >> 0x10) & 3;
                break;
            }
        } else {
            const AnimCurveTextureData* pData =
                reinterpret_cast<const AnimCurveTextureData*>(
                    pRandomTable->datas +
                    (rand >> 0x10) % pRandomTable->count * 4);
            data.wrap = pData->wrap;
            data.reverse = pData->reverse;
            data.texIdx = pData->texIdx;
        }
    }

    TextureData* pTex =
        reinterpret_cast<TextureData*>(pNameTable->datas[data.texIdx].work);
    *ppTex = pTex;
    u32 wrapShift = layer * 4;
    u32 reverseShift = layer * 2;

    pParticle->mParameter.mTextureWrap =
        static_cast<u16>(pParticle->mParameter.mTextureWrap &
                         ~(0xF << wrapShift)) |
        ((data.wrap & 0xF) << wrapShift);
    pParticle->mParameter.mTextureReverse =
        static_cast<u8>(pParticle->mParameter.mTextureReverse &
                        ~(0x3 << reverseShift)) |
        ((data.reverse & 0x3) << reverseShift);
}

void AnimCurveExecuteChildCreate(u8* pKey, u16 seed,
                                 const AnimCurveHeader* pHeader,
                                 const AnimCurveNameTable* pNameTable,
                                 const AnimCurveRandomTable* pRandomTable,
                                 Particle* pParticle, u32 div) {
    const AnimCurveChildData* pData;
    if (!pKey[2]) {
        pData = reinterpret_cast<const AnimCurveChildData*>(pKey + 0xC);
    } else {
        u16 randIdx = *reinterpret_cast<u16*>(pKey + 0xC);
        u32 rand = AnimCurveRandomInit(seed, pHeader->randomSeed, randIdx, div);
        if (pKey[2] & 2) {
            if (pRandomTable->count == 0) {
                return;
            }
            pData = reinterpret_cast<const AnimCurveChildData*>(
                pRandomTable->datas +
                (rand >> 0x10) % pRandomTable->count * 0xC);
        }
    }

    EmitterResource* pRes =
        reinterpret_cast<EmitterResource*>(pNameTable->datas[pData->nameIdx].work);
    if (pRes == NULL) {
        return;
    }

    if (pData->inheritSetting.type == 0) {
        pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
            ->mCreationQueue.AddParticleCreation(&pData->inheritSetting,
                                                 pParticle, pRes,
                                                 pParticle->mCalcRemain, NULL,
                                                 NULL);
    } else {
        pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
            ->mCreationQueue.AddEmitterCreation(&pData->inheritSetting,
                                                pParticle, pRes,
                                                pParticle->mCalcRemain, NULL,
                                                NULL);
    }
}

void AnimCurveExecuteChild(u8* pCmdList, Particle* pParticle, u32 origTick,
                           u16 seed, u32 life) {
    AnimCurveHeader* pHeader;
    AnimCurveKey* pKey;
    AnimCurveRandom* pRandom;
    AnimCurveRandomTable* pRandomTable;
    AnimCurveNameTable* pNameTable;
    getAnimHeaders(pCmdList, &pHeader, &pKey, &pRandom, &pRandomTable,
                   &pNameTable);

    bool endTurn;
    f32 tickStartF32;
    f32 tickEndF32;
    u16 tickStart;
    u32 divStart;
    calcTickInt(life, pHeader, origTick, &tickStart, &tickStartF32, &divStart,
                endTurn);

    u16 tickEnd;
    u32 divEnd;
    calcTickInt(life, pHeader, origTick + 1, &tickEnd, &tickEndF32, &divEnd);

    u8* ptrBase = pKey->datas;
    int i;
    if (divStart == divEnd) {
        if (tickStart == tickEnd) {
            if (!endTurn) {
                return;
            }
            tickEnd = 1;
        }
        if (tickStart < tickEnd) {
            int idx = searchKeySimple(ptrBase, 0x18, pKey->count, tickStart,
                                      true);
            u8* ptr = ptrBase + idx * 0x18;
            for (i = idx; i < pKey->count; ptr += 0x18, i++) {
                u16 frame = *reinterpret_cast<u16*>(ptr);
                if (frame < tickStart) {
                    continue;
                }
                if (tickEnd <= frame) {
                    break;
                }
                AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        } else {
            int idx = searchKeySimple(ptrBase, 0x18, pKey->count, tickStart,
                                      false);
            u8* ptr = ptrBase + idx * 0x18;
            for (i = idx; i >= 0; ptr -= 0x18, i--) {
                u16 frame = *reinterpret_cast<u16*>(ptr);
                if (tickStart < frame) {
                    continue;
                }
                if (frame <= tickEnd) {
                    break;
                }
                AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        }
    } else if (pHeader->processFlag & AnimCurveHeader::PROC_FLAG_TURN) {
        if (divStart % 2 == 0) {
            int idx = searchKeySimple(ptrBase, 0x18, pKey->count, tickStart,
                                      true);
            u8* ptr = ptrBase + idx * 0x18;
            for (i = idx; i < pKey->count; ptr += 0x18, i++) {
                u16 frame = *reinterpret_cast<u16*>(ptr);
                if (frame < tickStart) {
                    continue;
                }
                if (frame == pHeader->frameLength - 1) {
                    break;
                }
                AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        } else {
            int idx = searchKeySimple(ptrBase, 0x18, pKey->count, tickStart,
                                      false);
            u8* ptr = ptrBase + idx * 0x18;
            for (i = idx; i >= 0; ptr -= 0x18, i--) {
                u16 frame = *reinterpret_cast<u16*>(ptr);
                if (tickStart < frame) {
                    continue;
                }
                if (frame == 0) {
                    break;
                }
                AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        }

        u8* ptr2;
        for (u32 d = divStart + 1; d < divEnd; d++) {
            if (divStart % 2 == 0) {
                ptr2 = ptrBase;
                for (i = 0; i < pKey->count; ptr2 += 0x18, i++) {
                    u16 frame = *reinterpret_cast<u16*>(ptr2);
                    if (frame == pHeader->frameLength - 1) {
                        break;
                    }
                    AnimCurveExecuteChildCreate(ptr2, seed, pHeader, pNameTable,
                                                pRandomTable, pParticle,
                                                divStart);
                }
            } else {
                u8* ptr = ptrBase + (pKey->count - 1) * 0x18;
                for (i = pKey->count - 1; i >= 0; ptr -= 0x18, i--) {
                    u16 frame = *reinterpret_cast<u16*>(ptr);
                    if (frame == 0) {
                        break;
                    }
                    AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                                pRandomTable, pParticle,
                                                divStart);
                }
            }
        }

        if (divEnd % 2 == 0) {
            u8* ptr = ptrBase;
            for (i = 0; i < pKey->count; ptr += 0x18, i++) {
                u16 frame = *reinterpret_cast<u16*>(ptr);
                if (tickEnd <= frame) {
                    break;
                }
                AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        } else {
            u8* ptr = ptrBase + (pKey->count - 1) * 0x18;
            for (i = pKey->count - 1; i >= 0; ptr -= 0x18, i--) {
                u16 frame = *reinterpret_cast<u16*>(ptr);
                if (tickEnd >= frame) {
                    break;
                }
                AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        }
    } else {
        int idx = searchKeySimple(ptrBase, 0x18, pKey->count, tickStart, true);
        u8* ptr = ptrBase + idx * 0x18;
        for (i = idx; i < pKey->count; ptr += 0x18, i++) {
            u16 frame = *reinterpret_cast<u16*>(ptr);
            if (frame < tickStart) {
                continue;
            }
            AnimCurveExecuteChildCreate(ptr, seed, pHeader, pNameTable,
                                        pRandomTable, pParticle, divStart);
        }
        u8* p2;
        for (u32 d = divStart + 1; d < divEnd; d++) {
            p2 = ptrBase;
            for (i = 0; i < pKey->count; p2 += 0x18, i++) {
                AnimCurveExecuteChildCreate(p2, seed, pHeader, pNameTable,
                                            pRandomTable, pParticle, divStart);
            }
        }
        u8* p = ptrBase;
        for (i = 0; i < pKey->count; p += 0x18, i++) {
            u16 frame = *reinterpret_cast<u16*>(p);
            if (tickEnd <= frame) {
                break;
            }
            AnimCurveExecuteChildCreate(p, seed, pHeader, pNameTable,
                                        pRandomTable, pParticle, divStart);
        }
    }
}

void AnimCurveExecuteU8Baked(u8* pCmdList, u8* pTarget, u32 origTick, u32 life) {
    u8 enableFlag = pCmdList[3];
    u8 maxMask = AnimCurveMsbMaskTable[enableFlag];
    int count = AnimCurveBitCountTable[enableFlag];
    if (count == 0) {
        return;
    }

    const AnimCurveHeader* pHeader =
        reinterpret_cast<const AnimCurveHeader*>(pCmdList);
    u8* pData = pCmdList + sizeof(AnimCurveHeader);
    u16 tick = calcTickBaked(life, pHeader, origTick);
    u8* ptr = pData + count * tick;

    for (u16 mask = 1; mask <= maxMask; mask <<= 1, pTarget++) {
        if (enableFlag & mask) {
            *pTarget = *ptr++;
        }
    }
}

void AnimCurveExecuteF32Baked(u8* pCmdList, f32* pTarget, u32 origTick, u32 life) {
    u8 enableFlag = pCmdList[3];
    u8 maxMask = AnimCurveMsbMaskTable[enableFlag];
    int count = AnimCurveBitCountTable[enableFlag];
    if (count == 0) {
        return;
    }

    const AnimCurveHeader* pHeader =
        reinterpret_cast<const AnimCurveHeader*>(pCmdList);
    f32* pData = reinterpret_cast<f32*>(pCmdList + sizeof(AnimCurveHeader));
    u16 tick = calcTickBaked(life, pHeader, origTick);
    f32* ptr = pData + count * tick;

    for (u16 mask = 1; mask <= maxMask; mask <<= 1, pTarget++) {
        if (enableFlag & mask) {
            *pTarget = *ptr++;
        }
    }
}

// Definition order follows the original .sdata2 pool.
extern const f32 frameEpsilon = NW4R_MATH_FLT_EPSILON;
extern const f32 fixedPointScale = 0x10000;
extern const f32 hermiteThree = 3.0f;
extern const f32 hermiteTwo = 2.0f;
extern const f32 hermiteSlope = 1.5f;
extern const f32 hermiteNegativeTwo = -2.0f;
extern const f32 maxChannel = 0xFF;

} // namespace ef
} // namespace nw4r
