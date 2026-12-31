// RankingItemSelector: decides where the Miis stand on a ranking page. The time places a Mii from left to right, and a
// histogram of the times tells how tall the crowd is at that place.
// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef float f32;

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

extern "C" {
void __dl__FPv(void*);
}

struct Random {
    u64 data[3];
};

struct Time {
    u32 unk0;
    u16 mMinutes;      // 0x4
    u8 mSeconds;       // 0x6
    u16 mMilliseconds; // 0x8
    u8 mIsValid;       // 0xa
    u32 toMilliseconds() const { return (mMinutes * 60 + mSeconds) * 1000 + mMilliseconds; }
}; // 0xc

enum ItemKind {
    ITEM_NOBODY = -1,
    ITEM_BEST,
    ITEM_OTHER,
    ITEM_FRIEND,
    ITEM_YOU = 6,
    ITEM_NONE = 8,
};

struct RankingItem {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void start(); // 0x40
    u8 pad004[0x170];
    ItemKind mKind;        // 0x174
    u8 pad178[0xc];
    s32 mTime;        // 0x184: milliseconds or points, negative when there is none
    u8 pad188[8];
    f32 mDepth;       // 0x190
    u8 pad194[0x20];
}; // 0x1b4

// Numbers that set the look of the page.
struct Settings {
    f32 mHalfWidth;    // 0x00
    f32 mWidthPerItemWithoutTime; // 0x04
    f32 mFarDepth;     // 0x08
    f32 mNearDepth;    // 0x0c
    u8 pad10[0x5d];
    u8 mSpread[7];     // 0x6d: how much one Mii adds to its own place in the histogram and to those beside it
}; // 0x74

// The part of the downloaded ranking that is used here.
struct RankingData {
    s32 mPlayerCount;       // 0x00
    u8 pad04[4];
    Time mAverage;          // 0x08
    Time mBest;             // 0x14
    u8 pad20[0x5c];
    u8 mDistribution[100];  // 0x7c
};

struct RankingItemSelector {
    void* vtable;
    s32 mType;          // 0x04
    f32 mCenter;        // 0x08: the average time, in the middle of the page
    f32 mBest;          // 0x0c
    f32 mWorst;         // 0x10
    f32 mScale;         // 0x14
    s32 mGridTimes[6];  // 0x18: times with a label, -1 for no label
    bool mHasFineGrid;  // 0x30
    RankingItem** mItems; // 0x34
    s32 mCapacity;      // 0x38
    s32 mItemCount;     // 0x3c
    s32 mItemsWithoutTime; // 0x40
    u8 mHistogram[100]; // 0x44
    Random mRandom;     // 0xa8
}; // 0xc0

struct RankingItemSelectorTA : RankingItemSelector {
    u8 mDistribution[100]; // 0xc0
    s32 mCrowdSize;        // 0x124
};

struct RankingItemSelectorFriends : RankingItemSelector {};

// The class as its own code sees it.
struct SelectorTable {
    virtual void destroy();
    virtual f32 getDepth(u8 place);
};

extern "C" {
void __ct__Q24Util6RandomFv(Random*);
void __dt__Q24Util6RandomFv(Random*, int);
f32 nextF32__Q24Util6RandomFf(Random*, f32 end);
void qsort(void* items, u32 count, u32 size, s32 (*compare)(const void*, const void*));
void place__Q22UI11RankingItemFff(RankingItem*, f32 position, f32 depth); // RankingItem::place
void showTime__Q22UI12RankingRulerFlbf(void*, s32 time, u8 isFine, f32 position); // label of the grid: shows a time
void hide__Q22UI12RankingRulerFv(void*); // label of the grid: hides
extern Settings sRankingSettings__2UI;
extern void* lbl_1_data_8840[];
extern void* lbl_1_data_8850[];
extern void* lbl_1_data_8860[];

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX_TIME 5999999

static inline void construct(RankingItemSelector* self) {
    setVtable(self, lbl_1_data_8860);
    __ct__Q24Util6RandomFv(&self->mRandom);
}

static inline void destroy(RankingItemSelector* self) {
    if (self) {
        __dt__Q24Util6RandomFv(&self->mRandom, -1);
    }
}

static inline f32 clamp(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

static inline ItemKind getItemKind(const RankingItemSelector* self, s32 index) {
    return self->mItems[index]->mKind;
}

static inline s32 getItemTime(const RankingItemSelector* self, s32 index) {
    return self->mItems[index]->mTime;
}

static inline u8 getPlace(const RankingItemSelector* self, f32 time) {
    if (time < 0.0f) {
        return 0;
    }
    s32 place = 100.0f * ((time - self->mWorst) / (self->mBest - self->mWorst));
    if (place < 0) {
        return 0;
    }
    if (place >= 100) {
        return 99;
    }
    return place;
}

static inline f32 getTime(const RankingItemSelector* self, u8 place) {
    return self->mWorst + (f32)place * (self->mBest - self->mWorst) / 100.0f;
}

static inline void addItem(RankingItemSelector* self, RankingItem* item) {
    self->mItems[self->mItemCount] = item;
    self->mItemCount++;
}

// RankingItemSelector::RankingItemSelector
RankingItemSelector* fn_1_109608(RankingItemSelector* self) {
    construct(self);
    return self;
}

// RankingItemSelector::~RankingItemSelector
RankingItemSelector* fn_1_109648(RankingItemSelector* self, int type) {
    if (self) {
        __dt__Q24Util6RandomFv(&self->mRandom, -1);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// RankingItemSelector::init
void fn_1_1096A4(RankingItemSelector* self, s32 type, RankingItem** items, s32 capacity) {
    self->mType = type;
    self->mItems = items;
    self->mCapacity = capacity;
}

// RankingItemSelector::reset
void fn_1_1096B4(RankingItemSelector* self, u32 time) {
    self->mCenter = (f32)time;
    self->mBest = (f32)time - 1.0f;
    self->mWorst = 1.0f + (f32)time;
    self->mScale = sRankingSettings__2UI.mHalfWidth / (self->mBest - self->mCenter);
    for (s32 i = 0; i < 6; i++) {
        self->mGridTimes[i] = -1;
    }
    self->mHasFineGrid = false;
    self->mItemCount = 0;
    for (s32 i = 0; i < 100; i++) {
        self->mHistogram[i] = 0;
    }
    for (s32 i = 0; i < self->mCapacity; i++) {
        self->mItems[i] = 0;
    }
    self->mItemsWithoutTime = 0;
}

// RankingItemSelector::add
void fn_1_10989C(RankingItemSelector* self, RankingItem* item) {
    addItem(self, item);
}

// RankingItemSelector::countItemsWithoutTime
void fn_1_1098BC(RankingItemSelector* self) {
    self->mItemsWithoutTime = 0;
    for (s32 i = 0; i < self->mItemCount; i++) {
        if (self->mItems[i]->mTime < 0) {
            self->mItemsWithoutTime++;
        }
    }
}

f32 fn_1_109F78(RankingItemSelector* self, f32 time);

// RankingItemSelector::placeItems
void fn_1_109908(RankingItemSelector* self) {
    for (s32 i = 0; i < self->mItemCount; i++) {
        if (getItemKind(self, i) == ITEM_NONE) {
            continue;
        }
        u32 time = getItemTime(self, i);
        u8 place = getPlace(self, time);
        for (s32 j = 0; j < 7; j++) {
            u32 beside = place - 3 + j;
            if (beside <= 99) {
                s32 count = self->mHistogram[beside] + sRankingSettings__2UI.mSpread[j];
                self->mHistogram[beside] = count < 0x100 ? count : 0xff;
            }
        }
    }
    for (s32 i = 0; i < self->mItemCount; i++) {
        if (getItemKind(self, i) == ITEM_NONE) {
            continue;
        }
        s32 time = getItemTime(self, i);
        f32 position = fn_1_109F78(self, time);
        f32 depth = ((SelectorTable*)self)->getDepth(getPlace(self, time));
        place__Q22UI11RankingItemFff(self->mItems[i], position, depth);
    }
}

s32 fn_1_10A0B0(const void*, const void*);

// RankingItemSelector::sort
void fn_1_109BA8(RankingItemSelector* self) {
    qsort(self->mItems, self->mItemCount, sizeof(RankingItem*), fn_1_10A0B0);
}

// RankingItemSelector::startItems
void fn_1_109BC4(RankingItemSelector* self) {
    for (s32 i = 0; i < self->mItemCount; i++) {
        self->mItems[i]->start();
    }
}

static inline s32 roundUp(f32 value) {
    if (value >= 0.0f) {
        return (s32)value + 1;
    }
    return (s32)value;
}

// RankingItemSelector::makeGrid
void fn_1_109C34(RankingItemSelector* self) {
    if (self->mCenter - self->mBest < 300.0f) {
        self->mBest = self->mCenter - 300.0f;
    }
    if (self->mCenter - self->mBest > 150000.0f) {
        self->mCenter = 150000.0f + self->mBest;
    }
    self->mWorst = self->mCenter - (self->mBest - self->mCenter);
    self->mScale = sRankingSettings__2UI.mHalfWidth / (self->mBest - self->mCenter);
    f32 width = self->mWorst - self->mBest;
    s32 step;
    if (width <= 1000.0f) {
        step = 200;
    } else if (width <= 2000.0f) {
        step = 500;
    } else if (width <= 5000.0f) {
        step = 1000;
    } else if (width <= 10000.0f) {
        step = 2000;
    } else if (width <= 20000.0f) {
        step = 5000;
    } else if (width <= 60000.0f) {
        step = 10000;
    } else if (width <= 120000.0f) {
        step = 30000;
    } else {
        step = 60000;
    }
    s32 time = step * roundUp(self->mBest / (f32)step);
    for (s32 i = 0; i < 6; i++) {
        if ((f32)time < self->mWorst) {
            self->mGridTimes[i] = time;
        } else {
            self->mGridTimes[i] = -1;
        }
        time += step;
    }
    self->mHasFineGrid = step < 1000;
}

// RankingItemSelector::updateLabel
void fn_1_109E88(RankingItemSelector* self, void* label, s32 index) {
    s32 time = self->mGridTimes[index];
    if (time >= 0) {
        f32 position = self->mScale * ((f32)time - self->mCenter);
        showTime__Q22UI12RankingRulerFlbf(label, time, self->mHasFineGrid, position);
    } else {
        hide__Q22UI12RankingRulerFv(label);
    }
}

// RankingItemSelector::getPlace: the place in the histogram
u8 fn_1_109F08(RankingItemSelector* self, f32 time) {
    return getPlace(self, time);
}

// RankingItemSelector::getPosition: from left to right
__declspec(noinline) f32 fn_1_109F78(RankingItemSelector* self, f32 time) {
    if (time < 0.0f) {
        f32 offset = nextF32__Q24Util6RandomFf(&self->mRandom,
                                               (f32)self->mItemsWithoutTime * sRankingSettings__2UI.mWidthPerItemWithoutTime);
        return -sRankingSettings__2UI.mHalfWidth + offset;
    }
    f32 position = self->mScale * (time - self->mCenter);
    f32 start = -sRankingSettings__2UI.mHalfWidth + (f32)self->mItemsWithoutTime * sRankingSettings__2UI.mWidthPerItemWithoutTime;
    return clamp(position, start, sRankingSettings__2UI.mHalfWidth);
}

// RankingItemSelector::getTime
f32 fn_1_10A068(RankingItemSelector* self, u32 place) {
    return self->mWorst + (f32)place * (self->mBest - self->mWorst) / 100.0f;
}

// Sorts from the front to the back, and then by time.
s32 fn_1_10A0B0(const void* left, const void* right) {
    const RankingItem* a = *(const RankingItem**)left;
    s32 time;
    const RankingItem* b = *(const RankingItem**)right;
    if (a->mDepth > b->mDepth) {
        return -1;
    }
    if (a->mDepth < b->mDepth) {
        return 1;
    }
    time = a->mTime;
    if ((f32)time < 0.0f) {
        return 1;
    }
    s32 time2 = b->mTime;
    if ((f32)time2 < 0.0f) {
        return -1;
    }
    return time - time2;
}

// The same with the highest number first.
s32 fn_1_10A150(const void* left, const void* right) {
    const RankingItem* a = *(const RankingItem**)left;
    s32 time;
    const RankingItem* b = *(const RankingItem**)right;
    if (a->mDepth > b->mDepth) {
        return -1;
    }
    if (a->mDepth < b->mDepth) {
        return 1;
    }
    time = a->mTime;
    if ((f32)time < 0.0f) {
        return 1;
    }
    s32 time2 = b->mTime;
    if ((f32)time2 < 0.0f) {
        return -1;
    }
    return time2 - time;
}

// RankingItemSelectorTA::RankingItemSelectorTA
RankingItemSelectorTA* fn_1_10A1F0(RankingItemSelectorTA* self) {
    construct(self);
    setVtable(self, lbl_1_data_8850);
    return self;
}

// RankingItemSelectorTA::~RankingItemSelectorTA
RankingItemSelectorTA* fn_1_10A23C(RankingItemSelectorTA* self, int type) {
    if (self) {
        destroy(self);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// RankingItemSelectorTA::setRanking
void fn_1_10A29C(RankingItemSelectorTA* self, const RankingData* ranking, bool isWorldwide) {
    self->mCenter = (f32)ranking->mAverage.toMilliseconds();
    self->mBest = (f32)ranking->mBest.toMilliseconds();
    fn_1_109C34(self);
    for (s32 i = 0; i < 100; i++) {
        self->mDistribution[i] = ranking->mDistribution[i];
    }
    if (isWorldwide) {
        self->mCrowdSize = ranking->mPlayerCount * 150 / 100 + 50;
    } else {
        self->mCrowdSize = ranking->mPlayerCount * 105 / 100 + 35;
    }
}

// RankingItemSelectorTA::addCrowd
void fn_1_10A4C4(RankingItemSelectorTA* self, RankingItem* items) {
    u8 counts[100];
    s32 total = 0;
    for (s32 i = 0; i < 100; i++) {
        s32 missing = self->mDistribution[i] - self->mHistogram[i];
        counts[i] = missing > 0 ? missing : 1;
        total += counts[i];
    }
    s32 itemCount = (self->mCrowdSize - 1) * total / (255 * 100) + 1;
    s32 step = total / itemCount;
    s32 next = 0;
    s32 sum = 0;
    s32 i = 0;
    s32 place = 0;
    while (i < itemCount && place < 100) {
        if (next < sum) {
            f32 time = getTime(self, place);
            f32 position = fn_1_109F78(self, time);
            f32 depth = ((SelectorTable*)self)->getDepth(place);
            items[i].mTime = MIN((s32)time, MAX_TIME);
            place__Q22UI11RankingItemFff(&items[i], position, depth);
            next += step;
            addItem(self, &items[i]);
            i++;
        } else {
            sum += counts[place];
            place++;
        }
    }
}

// RankingItemSelectorTA::getDepth
f32 fn_1_10A768(RankingItemSelectorTA* self, u8 place) {
    u8 count = self->mHistogram[place] > self->mDistribution[place] ? self->mHistogram[place] : self->mDistribution[place];
    f32 depth = nextF32__Q24Util6RandomFf(&self->mRandom, (f32)count / 256.0f);
    return sRankingSettings__2UI.mNearDepth + depth * (sRankingSettings__2UI.mFarDepth - sRankingSettings__2UI.mNearDepth);
}

// RankingItemSelectorFriends::RankingItemSelectorFriends
RankingItemSelectorFriends* fn_1_10A7EC(RankingItemSelectorFriends* self) {
    construct(self);
    setVtable(self, lbl_1_data_8840);
    return self;
}

// RankingItemSelectorFriends::~RankingItemSelectorFriends
RankingItemSelectorFriends* fn_1_10A838(RankingItemSelectorFriends* self, int type) {
    if (self) {
        destroy(self);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

static inline ItemKind getKind(const RankingItem* item) {
    return item->mKind;
}

// RankingItemSelectorFriends::useTimesOfItems
void fn_1_10A898(RankingItemSelectorFriends* self) {
    s32 count = 0;
    f32 sum = 0.0f;
    s32 best = self->mType == 0 ? 0x7fffffff : 0;
    for (s32 i = 0; i < self->mItemCount; i++) {
        switch (getKind(self->mItems[i])) {
        case ITEM_BEST:
        case ITEM_OTHER:
        case ITEM_FRIEND:
            RankingItem** items = self->mItems;
            if (self->mItems[i]->mTime >= 0) {
                s32 time = items[i]->mTime;
                sum += (f32)time;
                count++;
                if (time < best) {
                    best = time;
                }
            }
            break;
        }
    }
    if (count > 0) {
        self->mCenter = sum / (f32)count;
        self->mBest = (f32)best;
    }
    fn_1_109C34(self);
    RankingItem* you = 0;
    for (s32 i = 0; i < self->mItemCount; i++) {
        if (self->mItems[i]->mKind == ITEM_YOU) {
            you = self->mItems[i];
            break;
        }
    }
    if (you) {
        f32 time = (9.0f * self->mBest + self->mCenter) / 10.0f;
        you->mTime = MIN((s32)time, MAX_TIME);
    }
}

// RankingItemSelectorFriends::getDepth
f32 fn_1_10AA48(RankingItemSelectorFriends* self, u8 place) {
    f32 depth = nextF32__Q24Util6RandomFf(&self->mRandom, (f32)self->mHistogram[place] / 256.0f);
    return sRankingSettings__2UI.mNearDepth + depth * (sRankingSettings__2UI.mFarDepth - sRankingSettings__2UI.mNearDepth);
}

}

extern "C" {


// RankingItemSelectorFriends
void* lbl_1_data_8840[] __attribute__((aligned(8))) = {
    0, 0,
    (void*)fn_1_10A838,
    (void*)fn_1_10AA48,
};

// RankingItemSelectorTA
void* lbl_1_data_8850[] __attribute__((aligned(8))) = {
    0, 0,
    (void*)fn_1_10A23C,
    (void*)fn_1_10A768,
};

// RankingItemSelector
void* lbl_1_data_8860[] = {
    0, 0,
    (void*)fn_1_109648,
};
}
