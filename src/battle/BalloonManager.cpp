#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

struct Vec3 {
    float x, y, z;
    void operator=(Vec3& v) { x = v.x; y = v.y; z = v.z; }
};

struct State { int id; u8 pad[12]; };
struct Balloon {
    virtual void destroy(int);
    virtual void reset();
    virtual void v10();
    virtual void v14();
    virtual void update();
    virtual void updateModel();
    virtual void init();
    u8 pad04[0x28];
    u16 flags;
    Vec3 position;
    Vec3 scale;
    u8 pad48[0xc];
    bool hidden;
    float transform[3][4];
    u8 pad88[0x2c];
    float size, previousSize;
    u8 padBC[0x30];
    Vec3 center, velocity, previousVelocity, rotation, previousRotation;
    float matrix[3][4];
    u8 pad158[0x20];
    State* states;
    u32 nextState;
    u32 state;
    u8 pad184;
    bool ready;

    bool available() { return nextState == state && ready; }
};

struct BalloonSlot {
    Balloon* object;
    u8 team, player, index;
};

struct PlayerBalloons {
    u8 count;
    Balloon* balloons[5];
};

struct BalloonManager {
    u8 playerCount, perTeam, total;
    BalloonSlot slots[120];
    PlayerBalloons players[12];
    u32 frame, startFrame;
    u8 events[12];

    void clearPlayers() {
        for (u8 i = 0; i < playerCount; i++) {
            players[i].count = 0;
            for (int j = 0; j < 5; ++j)
                players[i].balloons[j] = 0;
        }
    }
};

struct KartObjectManager { u8 pad[0x24]; u8 count; };

extern "C" {
extern KartObjectManager* spInstance__Q24Kart17KartObjectManager;
extern BalloonManager* lbl_1_bss_7068;
void* __nw__FUl(unsigned long);
void __dl__FPv(void*);
Balloon* __ct__16ObjBattleBalloonFUcUc(Balloon*, u8, u8);
void appear__16ObjBattleBalloonFUlUcUcb(Balloon*, u32, u8, u8, int);
void disappear__16ObjBattleBalloonFUlbb(Balloon*, u32, int, int);
void change__16ObjBattleBalloonFUlUcUc(Balloon*, u32, u8, u8);
void updateModel__6ObjectFv(Balloon*);
BalloonManager* fn_1_3594D0(BalloonManager*) __attribute__((never_inline));
void fn_1_359A40(BalloonManager*, u8, u8, int, u32, u8, u32) __attribute__((never_inline));
void fn_1_359C1C(BalloonManager*, u8, int, int, u32, u8, u32) __attribute__((never_inline));

void somethingcoinsorballoons() {
    if (!lbl_1_bss_7068) {
        int mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
        int battle = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
        if ((mode == 3 && battle == 0) || (mode == 9 && battle == 0) || (mode == 10 && battle == 0)) {
            BalloonManager* mgr = (BalloonManager*)__nw__FUl(sizeof(BalloonManager));
            if (mgr)
                mgr = fn_1_3594D0(mgr);
            lbl_1_bss_7068 = mgr;
        }
    }
}

void fn_1_359490() {
    if (lbl_1_bss_7068) {
        if (lbl_1_bss_7068)
            __dl__FPv(lbl_1_bss_7068);
        lbl_1_bss_7068 = 0;
    }
}

BalloonManager* fn_1_3594D0(BalloonManager* self) {
    self->playerCount = spInstance__Q24Kart17KartObjectManager->count;
    self->perTeam = self->playerCount * 5;
    self->total = self->perTeam * 2;
    self->clearPlayers();
    for (u8 i = 0; i < self->total; ++i) {
        u8 team = i / self->perTeam;
        Balloon* balloon = (Balloon*)__nw__FUl(0x1e4);
        if (balloon)
            balloon = __ct__16ObjBattleBalloonFUcUc(balloon, i, team);
        self->slots[i].object = balloon;
        balloon->init();
        self->slots[i].team = team;
    }
    return self;
}

BalloonManager* fn_1_3595E4(BalloonManager* self, int deleting) {
    if (self && deleting > 0)
        __dl__FPv(self);
    return self;
}

void fn_1_359624(BalloonManager* self) {
    self->clearPlayers();
    for (u8 i = 0; i < self->total; ++i) {
        self->slots[i].player = self->playerCount;
        self->slots[i].index = 5;
        self->slots[i].object->reset();
    }
    for (int i = 0; i < 12; ++i)
        self->events[i] = 0;
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode >=
            System::RaceConfig::Settings::CAMERA_MODE_TITLE_ONE_PLAYER &&
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode <=
            System::RaceConfig::Settings::CAMERA_MODE_TITLE_FOUR_PLAYER)
        self->startFrame = 0;
    else {
        int id = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
        bool online = id >= 7 && (int)(u32)id <= 10;
        if (online)
            self->startFrame = 0;
        else
            self->startFrame = 120;
    }
    self->frame = 0;
}

void fn_1_359778(BalloonManager* self) {
    if (self->frame == self->startFrame &&
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode !=
            System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW &&
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode !=
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
        for (u8 i = 0; i < self->playerCount; i++)
            fn_1_359A40(self, i, System::RaceConfig::spInstance->mRaceScenario.mPlayers[i].mTeam, 1, 0, 3, 20);
    }
    for (u8 i = 0; i < self->playerCount; i++) {
        if (System::RaceManager::spInstance->players[i]->flags & 0x10) {
            u8 count = self->players[i].count;
            if (count)
                fn_1_359C1C(self, i, 1, 1, 0, count, 0);
        }
    }
}

void fn_1_359894(BalloonManager* self) {
    for (u8 i = 0; i < self->total; i++)
        self->slots[i].object->update();
    for (u8 i = 0; i < self->total; i++)
        self->slots[i].object->updateModel();
    for (u8 i = 0; i < self->playerCount; i++)
        self->events[i] = 0;
    ++self->frame;
}

void updateModel__16ObjBattleBalloonFv(Balloon* self) {
    self->previousSize = self->size;
    self->previousVelocity = self->velocity;
    self->previousRotation = self->rotation;
    self->scale.x = self->size;
    self->scale.y = self->size;
    self->scale.z = self->size;
    float z = self->center.z, y = self->center.y, x = self->center.x;
    self->position.x = x;
    self->position.y = y;
    self->position.z = z;
    self->flags |= 13;
    self->hidden = false;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            self->transform[i][j] = self->matrix[i][j];
    self->transform[0][3] = (float)(double)self->position.x;
    self->transform[1][3] = (float)(double)self->position.y;
    self->transform[2][3] = (float)(double)self->position.z;
    updateModel__6ObjectFv(self);
}

void fn_1_359A40(BalloonManager* self, u8 player, u8 team, int animate, u32 delay, u8 count, u32 interval) {
    if (team >= 2)
        team = 0;
    u8 i;
    u32 start = self->frame + delay;
    if (5 - self->players[player].count <= count)
        count = 5 - self->players[player].count;
    u8 selected[5];
    u8 found = 0;
    for (u8 i = 0; i < self->total && found < count; i++) {
        BalloonSlot& slot = self->slots[i];
        if (slot.player >= self->playerCount && team == slot.team) {
            if (slot.object->states[slot.object->state].id == 0 && slot.object->available())
                selected[found++] = i;
        }
    }
    for (u8 i = 0; i < self->total && found < count; i++) {
        BalloonSlot& slot = self->slots[i];
        if (slot.player >= self->playerCount && team == slot.team)
            selected[found++] = i;
    }
    for (i = 0; i < found; ++i) {
        BalloonSlot& slot = self->slots[selected[i]];
        appear__16ObjBattleBalloonFUlUcUcb(slot.object, start + i * interval, player, self->players[player].count, animate);
        slot.player = player;
        slot.index = self->players[player].count;
        self->players[player].balloons[self->players[player].count] = slot.object;
        ++self->players[player].count;
    }
}

void fn_1_359C1C(BalloonManager* self, u8 player, int pop, int animate, u32 delay, u8 count, u32 interval) {
    u32 start = self->frame + delay;
    if (self->players[player].count <= count)
        count = self->players[player].count;
    for (u8 i = 0; i < count; i++) {
        u8 index = self->players[player].count - 1;
        for (u8 j = 0; j < self->total; j++) {
            if (player == self->slots[j].player && index == self->slots[j].index) {
                disappear__16ObjBattleBalloonFUlbb(self->slots[j].object, start + i * interval, pop, animate);
                self->slots[j].player = self->playerCount;
                self->slots[j].index = 5;
                self->players[player].balloons[index] = 0;
                --self->players[player].count;
                break;
            }
        }
    }
}

void fn_1_359D28(BalloonManager* self, u8 player, u8 from, u32 delay, u8 count, u32 interval) {
    if (player == from)
        return;
    if (!self->players[player].count)
        return;
    u32 start = self->frame + delay;
    if (self->players[from].count <= count)
        count = self->players[from].count;
    for (u8 i = 0; i < count; i++) {
        u8 index = self->players[from].count - 1;
        for (u8 j = 0; j < self->total; j++) {
            if (from == self->slots[j].player && index == self->slots[j].index) {
                u8 next = self->players[player].count;
                if (next < 5) {
                    change__16ObjBattleBalloonFUlUcUc(self->slots[j].object, start + i * interval, player, next);
                    self->slots[j].player = player;
                    self->slots[j].index = next;
                    self->players[player].balloons[next] = self->slots[j].object;
                    ++self->players[player].count;
                } else {
                    disappear__16ObjBattleBalloonFUlbb(self->slots[j].object, start + i * interval, 1, 1);
                    self->slots[j].player = self->playerCount;
                    self->slots[j].index = 5;
                }
                self->players[from].balloons[index] = 0;
                --self->players[from].count;
                break;
            }
        }
    }
}
}
