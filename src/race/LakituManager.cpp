// Class layouts adapted from Pulsar (MIT).
#include <rk_types.h>
#include <system/RaceConfig.hpp>
namespace Lakitu {
struct Vector { f32 x, y, z; };
struct Matrix { f32 m[3][4]; };
struct Movement {
    void* kart;
    u8 unk04[12];
    Vector translation, basePosition;
    Matrix matrix[3], transform;
    f32 phaseX, phaseY;
    bool oscillating;
    Vector kartPosition;
    u8 unk100[0x64];
    void* params;
};
struct EnableAction {
    void* vtable;
    u8 playerId;
    bool enabled;
    u8 unk06, maxLap;
};
struct Player {
    virtual ~Player();
    virtual void init();
    virtual void update();
    void* models[10];
    u8 unk2C[0x30];
    bool unk5C;
    u8 unk5D[0x3b];
    u8 actions[7][0x2c];
    void* kart;
    int mode;
    Vector position;
    u32 unk1E0, state, frames, animation, length;
    EnableAction* enable[5];
    u8 unk208[12];
    void* sound;
};
}
#include <egg/core/eggDisposer.hpp>
namespace Lakitu { class Manager; }
extern "C" Lakitu::Manager* lbl_1_bss_51D8;
namespace Lakitu {
class Manager {
public:
    EGG::TDisposer<Manager> disposer;
    virtual ~Manager();
    Player* players[4];
    int count;
    Manager();
    static void destroyInstance() {
        Manager* manager = lbl_1_bss_51D8;
        if (manager) {
            lbl_1_bss_51D8 = 0;
            delete manager;
        }
    }
};
}

template <> EGG::TDisposer<Lakitu::Manager>::~TDisposer() {
    Lakitu::Manager::destroyInstance();
}

using namespace Lakitu;
extern "C" Manager* JugemManager_createInstance() {
    if (!lbl_1_bss_51D8) lbl_1_bss_51D8 = new Manager();
    return lbl_1_bss_51D8;
}
extern "C" void fn_1_20DF48() { Manager::destroyInstance(); }

Lakitu::Manager::Manager() : count(0) {
    for (int i = 0; i < 4; ++i) players[i] = 0;
}

Lakitu::Manager::~Manager() {
    for (int i = 0; i < 4; ++i) {
        if (players[i]) {
            delete players[i];
            players[i] = 0;
        }
    }
}

extern "C" {
extern void* spInstance__Q24Kart17KartObjectManager;
bool isBattle();
void* getObject__Q24Kart17KartObjectManagerFl(void*, long);
bool isLocal__Q24Kart15KartObjectProxyFv(void*);
Player* __nw__FUl(u32);
Player* Jugem_ct(Player*, void*);
void Jugem_loadGraphics(Player*, u8);
void fn_1_211CA0(Player*);
void fn_1_211C48(Player*);
void fn_1_211BD4(Player*);
void Jugem_createEnableActions(Player*);
int Jugem_getPlayerId(Player*);
void Jugem_startRespawnAction(Player*);
void Jugem_setSomething(Player*, bool);
void Jugem_startCountdownAction(Player*);
void fn_1_212064(Player*, int);
int Jugem_getCountdownArmSwipeDuration();

void JugemManager_createJugems(Manager* self) {
    System::RaceConfig* config = System::RaceConfig::spInstance;
    u8 screens = config->mRaceScenario.mHudCount;
    bool replay = config->isTimeAttackReplay();
    bool ghost = (u32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode - 2 <= 2u;
    bool battle = isBattle();
    int mode = 0;
    if (battle) mode = 1;
    else if (screens > 1) mode = 2;
    for (u8 i = 0; i < screens; ++i) {
        s8 id = System::RaceConfig::spInstance->getHudPlayerId(i);
        if (id < 0) continue;
        void* kart = getObject__Q24Kart17KartObjectManagerFl(spInstance__Q24Kart17KartObjectManager, id);
        if (!isLocal__Q24Kart15KartObjectProxyFv(kart) && !replay && !ghost) continue;
        Player* player = __nw__FUl(sizeof(Player));
        if (player) player = Jugem_ct(player, kart);
        self->players[self->count] = player;
        Jugem_loadGraphics(self->players[self->count], i);
        self->players[self->count]->mode = mode;
        if (replay) fn_1_211CA0(self->players[self->count]);
        else if (ghost) fn_1_211C48(self->players[self->count]);
        else if (battle) fn_1_211BD4(self->players[self->count]);
        else Jugem_createEnableActions(self->players[self->count]);
        ++self->count;
    }
}

void JugemManager_init(Manager* self) {
    System::RaceConfig* config = System::RaceConfig::spInstance;
    if (config->mRaceScenario.mSettings.mCameraMode !=
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO &&
        (u32)config->mRaceScenario.mSettings.mGameMode - 11 > 1u)
        JugemManager_createJugems(self);
    for (int i = 0; i < 4; ++i)
        if (self->players[i]) self->players[i]->init();
}

void JugemManager_calc(Manager* self) {
    for (int i = 0; i < self->count; ++i)
        if (self->players[i]) self->players[i]->update();
}

void JugemManager_doEnableRespawnAction(Manager* self, u32 id) {
    for (int i = 0; i < self->count; ++i) {
        Player* player = self->players[i];
        if (player && id == (u8)Jugem_getPlayerId(player)) {
            Jugem_startRespawnAction(player);
            break;
        }
    }
}

void JugemManager_setVisible(Manager* self, u32 id, bool visible) {
    for (int i = 0; i < self->count; ++i) {
        Player* player = self->players[i];
        if (player && id == (u8)Jugem_getPlayerId(player)) {
            Jugem_setSomething(player, visible);
            break;
        }
    }
}

void fn_1_20E478(Manager* self, u32 id) {
    for (int i = 0; i < self->count; ++i) {
        Player* player = self->players[i];
        if (player && id == (u8)Jugem_getPlayerId(player)) {
            player->unk5C = false;
            break;
        }
    }
}

void JugemManager_startCountdownAnm(Manager* self) {
    for (int i = 0; i < self->count; ++i)
        if (self->players[i]) Jugem_startCountdownAction(self->players[i]);
}

void fn_1_20E558(Manager* self, int frame) {
    for (int i = 0; i < self->count; ++i)
        if (self->players[i]) fn_1_212064(self->players[i], frame);
}

int JugemManager_getCountdownStartFrame(Manager*, int frame) {
    return frame - Jugem_getCountdownArmSwipeDuration();
}
}
