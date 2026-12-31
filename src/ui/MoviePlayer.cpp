// MoviePlayer: plays the movies in the background of the menus, one after the other.
// Class layouts and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include <ui/Movie.hpp>

#include <rvl/os/os.h>

#define BUS_CLOCK (*(u32*)0x800000f8)
#define MILLISECONDS_TO_TICKS(time) ((time) * ((BUS_CLOCK / 4) / 1000))

using System::MovieManager;

namespace UI {

// Reads one point of a plane, which is stored in tiles of 8x4 points.
static inline u8 getPoint(const u8* plane, u16 width, u16 height, u16 x, u16 y) {
    s32 row = width / 8 * (y / 4) * 32 + y % 4 * 8;
    s32 column = x / 8 * 32 + x % 8;
    return plane[row + column];
}

extern "C" {
void fn_1_ED0C4(MoviePlayer* self);
}

MoviePlayer::MoviePlayer()
    : mIsValid(false), mThpCount(0), mOnMoviePrepared(nullptr),
      mCurThpIdx(-1), mCurTextureIdx(-1), mIsPaused(false) {}

MoviePlayer::~MoviePlayer() {}

void MoviePlayer::init() {
    mMovieManager.init();
}

void MoviePlayer::quit() {
    close();
    while (mMovieManager.mStatus != MovieManager::STATUS_CLOSED) {
        OSSleepTicks(MILLISECONDS_TO_TICKS(1));
    }
    MovieManager::quit();
}

void MoviePlayer::update() {
    if (mIsPaused) {
        return;
    }
    mMovieManager.checkForEnd();
    if (mCurThpIdx >= 0) {
        switch (mMovieManager.mStatus) {
        case MovieManager::STATUS_READY:
            if (mOnMoviePrepared != nullptr) {
                (*mOnMoviePrepared)(mCurThpIdx);
            }
            mMovieManager.requestPlay();
            break;
        case MovieManager::STATUS_FINISHED:
            mCurThpIdx++;
            if (!mR7PrepareArg && mCurThpIdx >= mThpCount) {
                mCurThpIdx = 0;
            }
            mMovieManager.requestClose();
            if (mCurThpIdx < mThpCount) {
                mMovieManager.requestPrepare(mThpPaths[mCurThpIdx], false);
            }
            break;
        }
        mIsValid = mMovieManager.getTexture(&mCurTextureInfo);
    } else {
        mIsValid = false;
        if (mThpCount > 0) {
            fn_1_ED0C4(this);
            if (mCurThpIdx >= 0) {
                mIsValid = mMovieManager.getTexture(&mCurTextureInfo);
            }
        }
    }
    if (mIsValid) {
        // The brightest of five squares at the bottom tells which picture this is.
        u8 brightest = 0;
        s32 index = 0;
        u16 y = mCurTextureInfo.height - 8;
        for (u8 i = 0; i < 5; i++) {
            u16 x = i * 16 + 8;
            if (x >= mCurTextureInfo.width) {
                break;
            }
            u8 brightness = getPoint(static_cast<const u8*>(mCurTextureInfo.y),
                                     mCurTextureInfo.width, mCurTextureInfo.height, x, y);
            if (brightness > brightest) {
                index = i;
                brightest = brightness;
            }
        }
        mCurTextureIdx = index;
    } else {
        mCurTextureIdx = -1;
    }
}

void MoviePlayer::prepare(const char** thpPaths, u32 thpCount,
                          PtmfHolderBase_1A<void, u32>* onMoviePrepared, bool r7) {
    close();
    mThpCount = (s32)thpCount;
    s32 i;
    for (i = 0; i < (s32)thpCount; i++) {
        mThpPaths[i] = thpPaths[i];
    }
    for (i = (s32)thpCount; i < 8; i++) {
        mThpPaths[i] = nullptr;
    }
    mR7PrepareArg = r7;
    mOnMoviePrepared = onMoviePrepared;
    fn_1_ED0C4(this);
}

extern "C" void fn_1_ECF68(MoviePlayer* self) {
    if (self->mCurThpIdx >= 0) {
        while (self->mMovieManager.mStatus == MovieManager::STATUS_CLOSED) {
            OSSleepTicks(MILLISECONDS_TO_TICKS(10LL));
        }
    }
}

void MoviePlayer::close() {
    if (mCurThpIdx >= 0) {
        mMovieManager.requestClose();
        mCurThpIdx = -1;
        mThpCount = 0;
    }
}

extern "C" const THPTexture* MoviePlayer_getCurTHPTextureInfo(const MoviePlayer* self) {
    return self->mIsValid ? &self->mCurTextureInfo : nullptr;
}

bool MoviePlayer::isPlaying() const {
    if (mIsPaused) {
        return false;
    }
    if (mCurThpIdx < 0) {
        return false;
    }
    return mMovieManager.mStatus == MovieManager::STATUS_PLAYING;
}

void MoviePlayer::pause() {
    mIsPaused = true;
    if (mMovieManager.mStatus == MovieManager::STATUS_PLAYING) {
        mMovieManager.requestPause();
    }
}

void MoviePlayer::play() {
    mIsPaused = false;
    if (mMovieManager.mStatus == MovieManager::STATUS_PAUSED) {
        mMovieManager.requestPlay();
    }
}

u32 MoviePlayer::getCurTextureIdx() const {
    return mCurTextureIdx;
}

extern "C" void fn_1_ED0C4(MoviePlayer* self) {
    if (self->mMovieManager.mStatus == MovieManager::STATUS_CLOSED) {
        s32 isLooped;
        if (self->mThpCount == 1) {
            if (self->mR7PrepareArg) {
                isLooped = false;
            } else {
                isLooped = true;
            }
        } else {
            isLooped = false;
        }
        self->mCurThpIdx = 0;
        self->mMovieManager.requestPrepare(self->mThpPaths[self->mCurThpIdx], isLooped);
    }
}

extern "C" u8 fn_1_ED110(const u8* plane, u16 width, u16 height, u16 x, u16 y) {
    int tile = x / 8 + width / 8 * (y / 4);
    int point = y % 4 * 8 + x % 8;
    return plane[tile * 32 + point];
}

} // namespace UI
