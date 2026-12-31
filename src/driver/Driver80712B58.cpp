// The end of the audio race manager and the constants of the whole class.
// Its other functions are in Driver80710A00.cpp and Driver80711A0C.cpp.

#include <rk_types.h>

#include <egg/math/eggVector.hpp>

#include "sound/LinkedRaceActor.hpp"

#ifndef FLT_MAX
#define FLT_MAX 3.4028234663852886e+38f
#endif

extern "C" {

extern void AudioLinkedRaceActor_toggle(u32, u32);
extern u32 fn_1_1F47C8(u32);
extern u32 fn_1_1FE378(u32);
extern u32 AudioActorHolder_compare(u32 self, u32 arg1);
extern u32 List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv(u32, u32);
extern void qsort(u32, u32, u32, u32);
extern f32 fn_1_1E9AC4(u32, u32, u32, f32);
extern u32 isEnding__17RKAwardDemoCameraCFv(u32);
extern void fade__Q25Audio16PlayersVolumeMgrFb(u32, u32);
extern u8 lbl_1_bss_4C4C[];
extern u8 sInstance__Q25Audio14RaceRSARPlayer[];
extern u8 sInstance__Q25Audio16PlayersVolumeMgr[];
extern u8 spInstance__17RKAwardDemoCamera[];

#pragma explicit_zero_data on
extern const f32 lbl_1_rodata_12770[1] = {0.0f};
extern const u16 lbl_1_rodata_12774[2] = {30, 0};
extern const u32 lbl_1_rodata_12778[5][3] = {
    {0x5C, 0x5E, 0x60}, {0x68, 0x69, 0x6A}, {0x62, 0x64, 0x66}, {0x6B, 0x6C, 0x6D}, {0x70, 0x71, 0x72},
};
#pragma explicit_zero_data reset

// How many actors of each type may sound, by number of local players.
extern const u8 sItemLimit[8] = {4, 4, 4, 5, 5};
extern const u8 sTypeFourLimit[8] = {4, 4, 5, 6, 6};
extern const u8 sObjectLimit[8] = {4, 4, 4, 6, 6};
extern const u8 sTypeSevenLimit[8] = {3, 3, 3, 4, 4};
extern const u8 sTypeThreeLimit[8] = {2, 2, 2, 2, 2};

extern const f32 lbl_1_rodata_127DC[1] = {1.0f};
extern const f32 lbl_1_rodata_127E0 = 0.2f;
extern const u8 lbl_1_rodata_127E4[4] = {0xFF, 0xFF, 0xFF, 0xFF};
extern const u8 lbl_1_rodata_127E8[4] = {0xFF, 0xFF, 0xFF, 0xFF};

// The audio race manager, only the members used below.
struct AudioRaceMgrSortView {
    u8 _000[0x4C];
    u8 localPlayerCount;            // 0x4c
    u8 _04d[0x70 - 0x4D];
    bool isSortingDisabled;         // 0x70
    u8 _071[0x78 - 0x71];
    u8 actorList[0x144 - 0x78];     // 0x78
    EGG::Vector3f listenerPos[4];   // 0x144
    bool sortsObjects;              // 0x174, flips every call
};

// Only for the casts from the LinkedRaceActor part to the whole actor.
struct ActorPart94 { u8 _00[0x94]; };
struct ActorPart8C { u8 _00[0x8C]; };
struct ObjectActorView : ActorPart94, Audio::LinkedRaceActor {};
struct TypeThreeActorView : ActorPart8C, Audio::LinkedRaceActor {};

static inline f32 getManhattanDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
    f32 x = a.x - b.x;
    f32 z = a.z - b.z;
    f32 y = a.y - b.y;
    x = __fabsf(x);
    y = __fabsf(y);
    z = __fabsf(z);
    return x + y + z;
}

struct ActorDistance {
    ActorDistance() : actor(nullptr), distance(FLT_MAX) {}
    void set(Audio::LinkedRaceActor* a, f32 d) {
        distance = d;
        actor = a;
    }

    Audio::LinkedRaceActor* actor;
    f32 distance;
};

// 0x80712b58 (0xBFCB) | Audio::RaceMgr::SortAndToggleActors
void AudioRaceMgr_sortAndToggleActors(u32 self) {
    AudioRaceMgrSortView* mgr = (AudioRaceMgrSortView*)self;
    if (mgr->isSortingDisabled) return;

    ActorDistance items[12];
    ActorDistance objects[300];
    ActorDistance typeFour[12];
    ActorDistance typeSeven[10];
    ActorDistance typeThree[60];
    u16 itemCount = 0;
    u16 objectCount = 0;
    u16 typeFourCount = 0;
    u16 typeSevenCount = 0;
    u16 typeThreeCount = 0;

    Audio::LinkedRaceActor* actor = nullptr;
    while ((actor = (Audio::LinkedRaceActor*)List_GetNext__Q24nw4r2utFPCQ34nw4r2ut4ListPCv((u32)mgr->actorList, (u32)actor))) {
        const EGG::Vector3f& pos = actor->getPosition();
        f32 minDistance = FLT_MAX;
        switch (*(const s32*)&actor->mActorType) {
        case 5:
        case 6:
            if (!mgr->sortsObjects) {
                for (int i = 0; i < mgr->localPlayerCount; i++) {
                    f32 distance = getManhattanDistance(mgr->listenerPos[i], pos);
                    if (minDistance > distance) minDistance = distance;
                }
                items[itemCount++].set(actor, minDistance);
            }
            break;
        case 4:
            if (!mgr->sortsObjects) {
                for (int i = 0; i < mgr->localPlayerCount; i++) {
                    f32 distance = getManhattanDistance(mgr->listenerPos[i], pos);
                    if (minDistance > distance) minDistance = distance;
                }
                typeFour[typeFourCount++].set(actor, minDistance);
            }
            break;
        case 0:
        case 1:
        case 2:
            if (mgr->sortsObjects) {
                bool isAlwaysOn = false;
                switch (actor->mObjectId) {
                case 0x65: case 0x70: case 0x74: case 0x76: case 0xC9: case 0xCE: case 0xD3: case 0xD5: case 0xEB:
                case 0xEF: case 0xF0: case 0xF2: case 0x16A: case 0x16F: case 0x170: case 0x171: case 0x175: case 0x176:
                case 0x18C: case 0x19D: case 0x1A3: case 0x1AB: case 0x1FF: case 0x205: case 0x20A: case 0x20C: case 0x20D:
                case 0x211: case 0x2D8: case 0x2DB: case 0x1478: case 0x2780: case 0x27E3:
                    isAlwaysOn = true;
                    AudioLinkedRaceActor_toggle((u32)actor, false);
                    break;
                case 0x73:
                    if (fn_1_1FE378((u32)static_cast<ObjectActorView*>(actor))) {
                        isAlwaysOn = true;
                        AudioLinkedRaceActor_toggle((u32)actor, true);
                    } else {
                        isAlwaysOn = false;
                    }
                    break;
                }
                if (!isAlwaysOn) {
                    for (int i = 0; i < mgr->localPlayerCount; i++) {
                        f32 distance = getManhattanDistance(mgr->listenerPos[i], pos);
                        if (minDistance > distance) minDistance = distance;
                    }
                    objects[objectCount++].set(actor, minDistance);
                }
            }
            break;
        case 7:
            if (!mgr->sortsObjects) {
                for (int i = 0; i < mgr->localPlayerCount; i++) {
                    f32 distance = getManhattanDistance(mgr->listenerPos[i], pos);
                    if (minDistance > distance) minDistance = distance;
                }
                typeSeven[typeSevenCount++].set(actor, minDistance);
            }
            break;
        case 3:
            if (!mgr->sortsObjects) {
                if (fn_1_1F47C8((u32)static_cast<TypeThreeActorView*>(actor))) {
                    for (int i = 0; i < mgr->localPlayerCount; i++) {
                        f32 distance = getManhattanDistance(mgr->listenerPos[i], pos);
                        if (minDistance > distance) minDistance = distance;
                    }
                    typeThree[typeThreeCount++].set(actor, minDistance);
                }
            }
            break;
        }
    }

    if (mgr->sortsObjects) {
        qsort((u32)objects, objectCount, sizeof(ActorDistance), (u32)AudioActorHolder_compare);
    } else {
        qsort((u32)items, itemCount, sizeof(ActorDistance), (u32)AudioActorHolder_compare);
        qsort((u32)typeFour, typeFourCount, sizeof(ActorDistance), (u32)AudioActorHolder_compare);
        qsort((u32)typeSeven, typeSevenCount, sizeof(ActorDistance), (u32)AudioActorHolder_compare);
        qsort((u32)typeThree, typeThreeCount, sizeof(ActorDistance), (u32)AudioActorHolder_compare);
    }

    if (mgr->sortsObjects) {
        for (int i = 0; i < 300; i++) {
            if (!objects[i].actor) break;
            if (i < sObjectLimit[mgr->localPlayerCount]) AudioLinkedRaceActor_toggle((u32)objects[i].actor, false);
            else AudioLinkedRaceActor_toggle((u32)objects[i].actor, true);
        }
    } else {
        for (int i = 0; i < 12; i++) {
            if (!items[i].actor) break;
            if (i < sItemLimit[mgr->localPlayerCount]) AudioLinkedRaceActor_toggle((u32)items[i].actor, false);
            else AudioLinkedRaceActor_toggle((u32)items[i].actor, true);
        }
        for (int i = 0; i < 12; i++) {
            if (!typeFour[i].actor) break;
            if (i < sTypeFourLimit[mgr->localPlayerCount]) AudioLinkedRaceActor_toggle((u32)typeFour[i].actor, false);
            else AudioLinkedRaceActor_toggle((u32)typeFour[i].actor, true);
        }
        for (int i = 0; i < 10; i++) {
            if (!typeSeven[i].actor) break;
            if (i < sTypeSevenLimit[mgr->localPlayerCount]) AudioLinkedRaceActor_toggle((u32)typeSeven[i].actor, false);
            else AudioLinkedRaceActor_toggle((u32)typeSeven[i].actor, true);
        }
        for (int i = 0; i < 60; i++) {
            if (!typeThree[i].actor) break;
            if (i < sTypeThreeLimit[mgr->localPlayerCount]) AudioLinkedRaceActor_toggle((u32)typeThree[i].actor, false);
            else AudioLinkedRaceActor_toggle((u32)typeThree[i].actor, true);
        }
    }
    mgr->sortsObjects = !mgr->sortsObjects;
}

// 0x80713754 (0x54B) | Audio::RaceMgr::SetKartSound
void AudioRaceMgr_setKartSound(u32 self, u32 sound) {
    u8 i = *(u8*)(self + 0x28);
    for (; i < 4; i++) {
        if (*(u32*)(self + ((u8)i << 2) + 0x18) == 0) {
            *(u32*)(self + ((u8)i << 2) + 0x18) = sound;
            u8 activeCount, nextSlot;
            nextSlot = *(volatile u8*)(self + 0x28);
            activeCount = *(volatile u8*)(self + 0x29);
            *(u8*)(self + 0x28) = nextSlot + 1;
            *(u8*)(self + 0x29) = activeCount + 1;
            return;
        }
    }
}

// 0x807137a8 (0x44B)
f32 fn_1_2033F4(u32 self) {
    if (*(u32*)(self + 0x2C) != 0) {
        return fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 4, 0, lbl_1_rodata_12770[0]);
    }
    return fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 4, 0, lbl_1_rodata_127DC[0]);
}

// 0x807137ec (0x8B)
s32 fn_1_203438() {
    return 0x1E;
}

// 0x807137f4 (0x9CB)
void fn_1_203440(u32 self) {
    s32 section = *(s32*)(*(u8**)sInstance__Q25Audio14RaceRSARPlayer + 0x10);
    switch (section) {
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0xD:
        if (*(s32*)(self + 0x48) == 0xC) {
            return;
        }
        break;
    default:
        return;
    }
    u32 playing = isEnding__17RKAwardDemoCameraCFv(*(u32*)spInstance__17RKAwardDemoCamera);
    if (playing == 0 && *(u8*)(self + 0x176) == 1) {
        fade__Q25Audio16PlayersVolumeMgrFb(*(u32*)sInstance__Q25Audio16PlayersVolumeMgr, 0);
    }
    *(u8*)(self + 0x176) = (u8)playing;
}

extern const f32 lbl_1_rodata_127F0 = 127.0f;

} // extern "C"
