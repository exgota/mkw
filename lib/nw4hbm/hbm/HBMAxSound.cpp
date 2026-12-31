#include <homebuttonMiniLib/HBMAxSound.h>
#include <homebuttonMiniLib/mix.h>
#include <homebuttonMiniLib/seq.h>
#include <homebuttonMiniLib/syn.h>

#include <revolution/AI.h>
#include <revolution/ARC.h>
#include <revolution/AX.h>
#include <revolution/OS.h>

extern "C" {
BOOL AICheckInit(void);
double log10(double x);
}

namespace {

const int PLAYER_MAX = 4;
const int MANUAL_PLAYER_MAX = 3;
const int MESSAGE_MAX = 4;
const u32 STACK_SIZE = 0x4000;

const OSMessage MESSAGE_AUDIO_FRAME = (OSMessage)1;
const OSMessage MESSAGE_EXIT = (OSMessage)8;

struct SeqPlayer {
    HBMSEQSEQUENCE sequence; // at 0x0
    bool active;             // at 0x2E1C
    SeqPlayer* next;         // at 0x2E20
    SeqPlayer* prev;         // at 0x2E24
    int id;                  // at 0x2E28
};

struct SeqPlayerList {
    SeqPlayer* head; // at 0x0
    SeqPlayer* tail; // at 0x4
};

struct Work {
    SeqPlayer players[PLAYER_MAX];          // at 0x0
    SeqPlayer manualPlayers[MANUAL_PLAYER_MAX]; // at 0xB8B0
    SeqPlayerList playerList;                   // at 0x14334
    SeqPlayerList manualPlayerList;             // at 0x1433C
    u32 unk_14344;                              // at 0x14344
    AXOutCallback oldCallback;                // at 0x14348
    ARCHandle handle;                           // at 0x1434C
    OSThread thread;                            // at 0x14368
    OSMessageQueue queue;                       // at 0x14680
    OSMessage messages[MESSAGE_MAX];            // at 0x146A0
    u8* stack;                                  // at 0x146B0
    void* wt;                                   // at 0x146B4
    void* pcm;                                  // at 0x146B8
    u8 unk_146BC[0x14700 - 0x146BC];            // at 0x146BC
};

Work* sWork;

const char WT_FILENAME[] = "wt\\HomeButtonSe.wt";
const char PCM_FILENAME[] = "wt\\HomeButtonSe.pcm";

const char* SEQ_FILENAMES[] = {
    "midi\\00_home_button.mid",
    "midi\\01_return_app.mid",
    "midi\\02_goto_menu.mid",
    "midi\\03_reset_app.mid",
    "midi\\04_focus.mid",
    "midi\\05_select.mid",
    "midi\\06_cancel.mid",
    "midi\\07_open_controller.mid",
    "midi\\08_close_controller.mid",
    "midi\\09_volume_plus.mid",
    "midi\\10_volume_minus.mid",
    "midi\\11_volume_plus_limit.mid",
    "midi\\12_volume_minus_limit.mid",
    "midi\\13_nothing_done.mid",
    "midi\\14_vibe_on.mid",
    "midi\\15_vibe_off.mid",
    "midi\\16_start_connect_window.mid",
    "midi\\17_connected1.mid",
    "midi\\18_connected2.mid",
    "midi\\19_connected3.mid",
    "midi\\20_connected4.mid",
    "midi\\21_end_connect_window.mid",
    "midi\\22_manual_open.mid",
    "midi\\23_manual_focus.mid",
    "midi\\24_manual_select.mid",
    "midi\\25_manual_scroll.mid",
    "midi\\26_manual_cancel.mid",
    "midi\\27_manual_return_app.mid",
};

inline SeqPlayerList* GetPlayerList(int id) {
    switch (id) {
    case 4:
    case 23:
    case 25:
        return &sWork->manualPlayerList;
    default:
        return &sWork->playerList;
    }
}

inline void AppendPlayer(SeqPlayer* player) {
    SeqPlayerList* list = GetPlayerList(player->id);

    if (list->tail == NULL) {
        list->head = player;
        list->tail = player;
        player->next = NULL;
        player->prev = NULL;
    } else {
        list->tail->next = player;
        player->prev = list->tail;
        player->next = NULL;
        list->tail = player;
    }
}

inline void StopPlayer(SeqPlayer* player) {
    SeqPlayerList* list = GetPlayerList(player->id);

    HBMSEQSetState(&player->sequence, HBMSEQ_STATE_STOPPED);
    HBMSEQRemoveSequence(&player->sequence);
    player->active = false;

    if (player->prev == NULL) {
        list->head = player->next;
    } else {
        player->prev->next = player->next;
    }

    if (player->next == NULL) {
        list->tail = player->prev;
    } else {
        player->next->prev = player->prev;
    }

    player->next = NULL;
    player->prev = NULL;
}

SeqPlayer* GetFreePlayer(int id) {
    SeqPlayer* players;
    int num;

    switch (id) {
    case 4:
    case 23:
    case 25:
        players = sWork->manualPlayers;
        num = MANUAL_PLAYER_MAX;
        break;
    default:
        players = sWork->players;
        num = PLAYER_MAX;
        break;
    }

    SeqPlayer* player = NULL;

    for (int i = 0; i < num; i++) {
        if (!players[i].active) {
            player = &players[i];
            player->active = true;
            break;
        }
    }

    if (player == NULL) {
        player = GetPlayerList(id)->head;
        StopPlayer(player);
        player->active = true;
    }

    return player;
}

void AudioFrameCallback() {
    if (sWork != NULL) {
        OSSendMessage(&sWork->queue, MESSAGE_AUDIO_FRAME, 0);

        if (sWork->oldCallback != NULL) {
            sWork->oldCallback();
        }
    }
}

inline void UpdatePlayerList(SeqPlayerList* list) {
    SeqPlayer* player = list->head;

    while (player != NULL) {
        SeqPlayer* next = player->next;

        if (player->active && HBMSEQGetState(&player->sequence) == HBMSEQ_STATE_STOPPED) {
            StopPlayer(player);
        }

        player = next;
    }
}

void* AudioSoundThreadProc(void*) {
    OSMessage message = NULL;

    while (true) {
        OSReceiveMessage(&sWork->queue, &message, OS_MSG_BLOCKING);

        if (message == MESSAGE_AUDIO_FRAME) {
            HBMSEQRunAudioFrame();
            HBMSYNRunAudioFrame();
            HBMMIXUpdateSettings();

            if (sWork != NULL) {
                UpdatePlayerList(&sWork->playerList);
                UpdatePlayerList(&sWork->manualPlayerList);
            }
        } else if (message == MESSAGE_EXIT) {
            break;
        }
    }

    return NULL;
}

inline void* GetArcFile(ARCHandle* handle, const char* path) {
    ARCFileInfo info;

    if (!ARCOpen(handle, path, &info)) {
        return NULL;
    }

    return ARCGetStartAddrInMem(&info);
}

// Converts a linear gain to units of 0.1 dB
inline int GainToVolume(f32 gain) {
    f32 silence = 0.0f;

    if (gain <= silence) {
        return -904;
    }

    return 10.0f * (20.0f * static_cast<f32>(log10(gain)));
}

} // namespace

namespace homebutton {

void PlaySeq(int id) {
    u8* midiStream = static_cast<u8*>(GetArcFile(&sWork->handle, SEQ_FILENAMES[id]));

    if (midiStream != NULL) {
        SeqPlayer* player = GetFreePlayer(id);

        HBMSEQAddSequence(&player->sequence, midiStream, sWork->wt, sWork->pcm, 0);
        HBMSEQSetState(&player->sequence, HBMSEQ_STATE_RUNNING);
        player->id = id;
        AppendPlayer(player);
    }
}

void InitAxSound(const void* pArc, void* pMemBuf, u32 memSize) {
    if (memSize < sizeof(Work) + STACK_SIZE) {
        return;
    }

    if (!AICheckInit()) {
        AIInit(NULL);
        AXInit();
    }

    HBMMIXInit();
    HBMSYNInit();
    HBMSEQInit();

    Work* work = static_cast<Work*>(pMemBuf);

    for (int i = 0; i < PLAYER_MAX; i++) {
        work->players[i].active = false;
        work->players[i].next = NULL;
        work->players[i].prev = NULL;
    }

    for (int i = 0; i < MANUAL_PLAYER_MAX; i++) {
        work->manualPlayers[i].active = false;
        work->manualPlayers[i].next = NULL;
        work->manualPlayers[i].prev = NULL;
    }

    work->wt = NULL;
    work->pcm = NULL;
    work->stack = static_cast<u8*>(pMemBuf) + sizeof(Work);
    work->playerList.head = NULL;
    work->playerList.tail = NULL;
    work->manualPlayerList.head = NULL;
    work->manualPlayerList.tail = NULL;

    if (!ARCInitHandle(const_cast<void*>(pArc), &work->handle)) {
        return;
    }

    ARCFileInfo wtInfo;

    if (!ARCOpen(&work->handle, WT_FILENAME, &wtInfo)) {
        return;
    }

    work->wt = ARCGetStartAddrInMem(&wtInfo);

    ARCFileInfo pcmInfo;

    if (!ARCOpen(&work->handle, PCM_FILENAME, &pcmInfo)) {
        return;
    }

    work->pcm = ARCGetStartAddrInMem(&pcmInfo);

    OSInitMessageQueue(&work->queue, work->messages, MESSAGE_MAX);

    u32 stackSize = memSize - sizeof(Work);

    if (!OSCreateThread(&work->thread, AudioSoundThreadProc, NULL,
                        work->stack + memSize - sizeof(Work), stackSize, 4, 0)) {
        return;
    }

    sWork = work;
    OSResumeThread(&work->thread);
    work->oldCallback = AXRegisterCallback(AudioFrameCallback);
}

void AxSoundMain() {}

void StopAllSeq() {
    if (sWork == NULL) {
        return;
    }

    for (int i = 0; i < PLAYER_MAX; i++) {
        SeqPlayer* player = &sWork->players[i];

        if (player->active) {
            StopPlayer(player);
        }
    }

    for (int i = 0; i < MANUAL_PLAYER_MAX; i++) {
        SeqPlayer* player = &sWork->manualPlayers[i];

        if (player->active) {
            StopPlayer(player);
        }
    }
}

void SetVolumeAllSeq(f32 gain) {
    if (sWork == NULL) {
        return;
    }

    int volume = GainToVolume(gain);

    if (volume > 60) {
        volume = 60;
    }

    if (volume < -904) {
        volume = -904;
    }

    for (int i = 0; i < PLAYER_MAX; i++) {
        SeqPlayer* player = &sWork->players[i];

        if (player->active) {
            HBMSEQSetVolume(&player->sequence, volume);
        }
    }

    for (int i = 0; i < MANUAL_PLAYER_MAX; i++) {
        SeqPlayer* player = &sWork->manualPlayers[i];

        if (player->active) {
            HBMSEQSetVolume(&player->sequence, volume);
        }
    }
}

void SetSoundMode(u32 mode) {
    HBMMIXSetSoundMode(mode);
}

} // namespace homebutton
