#include <egg/core/eggDisposer.hpp>
#include <egg/core/eggHeap.hpp>
#include <host_system/SystemManager.hpp>
#include <rk_types.h>
#include <system/InitScene.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/section/SystemBMGHolder.hpp>

struct NANDFileInfo {
    u8 data[0x8C];
};

class NandManager;
extern "C" NandManager* lbl_1_bss_40;

class NandManager {
public:
    EGG::TDisposer<NandManager> mDisposer;
    NandManager();
    virtual ~NandManager();
    static void destroyInstance();

    u8 busy;
    u8 busy2;
    u8 pad16[2];
    s32 field18;
    void* bannerArc;
    u8* saveBuf;
    void* saveBanner;
};
static_assert(sizeof(NandManager) == 0x28);

namespace System {
extern void* ptr_Nwc24Manager;
}

static const char* sRksysPath = "rksys.dat";
static const char* sWc24DlPath = "wc24dl.vff";
static const char* sWc24ScrPath = "wc24scr.vff";
static const char* sBannerTplPath = "/Boot/savebanner.tpl";
static const char* sBannerBinPath = "banner.bin";
static const char* sDrivePath = "C";
static const char* sFullBannerPath = "/title/00010000/524d4750/data/banner.bin";

extern "C" {
void* SaveBanner_create(EGG::Heap* heap);
void SaveBanner_initBanner(void* banner, void* arc, int flag, const wchar_t* msgA, const wchar_t* msgB);

int NandUtil_open(const char* path, NANDFileInfo* info, int mode);
int NandUtil_read(NANDFileInfo* info, void* buf, u32 len, u32 offset);
int NandUtil_write(NANDFileInfo* info, void* buf, u32 len, u32 offset);
int NandUtil_close(NANDFileInfo* info);
int NandUtil_getLength(NANDFileInfo* info, u32* length);
int NandUtil_create(const char* path, u8 perm);
s32 NandUtil_getType(const char* path, s32* type);
s32 NandUtil_delete(const char* path);
s32 NandUtil_check(u32 numBlocks, u32 numInodes, u32* answer);
int SaveBanner_existBannerFile(void* banner);
int SaveBanner_isErrorOccured(void* banner);
void SaveBanner_saveBannerFile(void* banner);
void SaveBanner_createBannerFile(void* banner, u8 perm, int flag);
void* memset(void* dst, int val, u32 len);
int fn_1_42AE4(const char* mgr, const char* path);
int fn_1_42DCC(const char* mgr, void* name, void** handle, int flag);
int fn_1_42F60(const char* mgr, void* handle, void* buf, u32 len, u32 offset);
int fn_1_431B0(const char* mgr, void* handle);
int fn_1_42C84(const char* mgr);
s32 fn_1_162914(void* nwc24);
}

template <>
EGG::TDisposer<NandManager>::~TDisposer() {
    NandManager::destroyInstance();
}

extern "C" NandManager* NandManager_initStaticInstance()
{
    if (lbl_1_bss_40 == 0) {
        lbl_1_bss_40 = new NandManager();
    }
    return lbl_1_bss_40;
}

void NandManager::destroyInstance()
{
    NandManager* inst = lbl_1_bss_40;
    if (inst) {
        lbl_1_bss_40 = 0;
        delete inst;
    }
}

NandManager::NandManager()
{
    field18 = 1;
    bannerArc = 0;
    saveBuf = new (0x20) u8[0x2800];
    busy = 0;
    static_cast<volatile u8&>(busy2) = 0;
}

NandManager::~NandManager()
{
    delete[] saveBuf;
}

extern "C" void NandManager_init(NandManager* self)
{
    self->bannerArc = System::SystemManager::ripFromDisc(
        sBannerTplPath, System::InitScene::spInstance->getB(), true, nullptr);
    self->saveBanner = SaveBanner_create(System::InitScene::spInstance->getA());
    UI::SystemBMGHolder* holder = UI::SectionMgr::sInstance->mSystemBMG;
    SaveBanner_initBanner(self->saveBanner, self->bannerArc, 1,
        holder->getMessage(UI::SystemBMGHolder::MESSAGE_SAVE_TITLE),
        holder->getMessage(UI::SystemBMGHolder::MESSAGE_SAVE_SUBTITLE));
}

extern "C" int NandManager_readSave(NandManager* self, void* buf, u32 len, u32 offset, int flag)
{
    NANDFileInfo info;
    int result;
    int closeResult;

    if (flag != 0 || self->busy == 0) {
        self->busy = 1;
    }

    result = NandUtil_open(sRksysPath, &info, 1);
    if (result == 0) {
        result = NandUtil_read(&info, buf, len, offset);
        closeResult = NandUtil_close(&info);
        if (closeResult != 0) {
            result = 8;
        } else if (result == 0) {
            result = closeResult;
        }
    }

    self->busy = 0;
    return result;
}

extern "C" int NandManager_readFile(NandManager* self, const char* path, void* buf, u32 len, u32 offset)
{
    NANDFileInfo info;
    int result;
    int closeResult;

    result = NandUtil_open(path, &info, 1);
    if (result == 0) {
        result = NandUtil_read(&info, buf, len, offset);
        closeResult = NandUtil_close(&info);
        if (closeResult != 0) {
            result = 8;
        } else if (result == 0) {
            result = closeResult;
        }
    }
    return result;
}

extern "C" int NandManager_checkSaveLength(NandManager* self, u32 expected)
{
    u32 length;
    NANDFileInfo info;
    int result;
    int closeResult;

    self->busy = 1;
    length = 0;
    result = NandUtil_open(sRksysPath, &info, 1);
    if (result == 0) {
        result = NandUtil_getLength(&info, &length);
        if (result == 0) {
            if (length != expected) {
                result = 3;
            }
        }
        closeResult = NandUtil_close(&info);
        if (closeResult != 0) {
            result = 8;
        } else if (result == 0) {
            result = closeResult;
        }
    }
    self->busy = 0;
    return result;
}

extern "C" int NandManager_writeSave(NandManager* self, void* buf, u32 len, u32 offset, int flag)
{
    NANDFileInfo info;
    const char* path;
    int result;

    if (flag != 0 || self->busy == 0) {
        self->busy = 1;
    }

    path = sRksysPath;
    result = NandUtil_open(path, &info, 2);
    if (result == 4) {
        result = NandUtil_create(path, 0x30);
        if (result == 0) {
            result = NandUtil_open(path, &info, 2);
        }
    }
    if (result == 0) {
        result = NandUtil_write(&info, buf, len, offset);
        int closeResult = NandUtil_close(&info);
        if (closeResult != 0) {
            result = 8;
        } else if (result == 0) {
            result = closeResult;
        }
    }
    if (result == 0) {
        int exists = SaveBanner_existBannerFile(self->saveBanner);
        int err = SaveBanner_isErrorOccured(self->saveBanner);
        if (err == 0) {
            if (exists) {
                SaveBanner_saveBannerFile(self->saveBanner);
            } else {
                SaveBanner_createBannerFile(self->saveBanner, 0x30, 0);
            }
            err = SaveBanner_isErrorOccured(self->saveBanner);
        }
        if (err != 0) {
            self->busy = 0;
            return 5;
        }
    }
    self->busy = 0;
    return result;
}

extern "C" int NandManager_writeFile(NandManager* self, const char* path, void* buf, u32 len, u32 offset)
{
    NANDFileInfo info;
    int result;
    int closeResult;

    result = NandUtil_open(path, &info, 2);
    if (result == 4) {
        result = NandUtil_create(path, 0x30);
        if (result == 0) {
            result = NandUtil_open(path, &info, 2);
        }
    }
    if (result == 0) {
        result = NandUtil_write(&info, buf, len, offset);
        closeResult = NandUtil_close(&info);
        if (closeResult != 0) {
            result = 8;
        } else if (result == 0) {
            result = closeResult;
        }
    }
    return result;
}

extern "C" int fn_1_1C138(NandManager* self, void* name, void* buf, u32 len, u32 offset)
{
    void* handle;
    int result;

    if (self->busy2 == 0) {
        self->busy2 = 1;
    }

    result = fn_1_42AE4(sDrivePath, sWc24DlPath);
    if (result == 0) {
        result = fn_1_42DCC(sDrivePath, name, &handle, 0);
        if (result == 0) {
            result = fn_1_42F60(sDrivePath, handle, buf, len, offset);
            int closeHandle = fn_1_431B0(sDrivePath, handle);
            if (closeHandle != 0) {
                result = closeHandle;
            }
        }
        int closeMgr = fn_1_42C84(sDrivePath);
        if (closeMgr != 0) {
            result = closeMgr;
        }
    }
    self->busy2 = 0;
    return result;
}

extern "C" int fn_1_1C21C(NandManager* self, const char* path, void* name, void* buf, u32 len, u32 offset)
{
    void* handle;
    int result;

    result = fn_1_42AE4(sDrivePath, path);
    if (result == 0) {
        result = fn_1_42DCC(sDrivePath, name, &handle, 0);
        if (result == 0) {
            result = fn_1_42F60(sDrivePath, handle, buf, len, offset);
            int closeHandle = fn_1_431B0(sDrivePath, handle);
            if (closeHandle != 0) {
                result = closeHandle;
            }
        }
        int closeMgr = fn_1_42C84(sDrivePath);
        if (closeMgr != 0) {
            result = closeMgr;
        }
    }
    return result;
}

extern "C" int NandManager_createRKSYS(NandManager* self, u32 length)
{
    NANDFileInfo info;
    int result;
    int exists;
    int err;
    u32 offset;
    u32 chunk;

    exists = SaveBanner_existBannerFile(self->saveBanner);
    err = SaveBanner_isErrorOccured(self->saveBanner);
    if (err == 0) {
        if (exists) {
            SaveBanner_saveBannerFile(self->saveBanner);
        } else {
            SaveBanner_createBannerFile(self->saveBanner, 0x30, 0);
        }
        err = SaveBanner_isErrorOccured(self->saveBanner);
    }
    if (err != 0) {
        return 5;
    }

    memset(self->saveBuf, 0, 0x2800);

    result = NandUtil_open(sRksysPath, &info, 2);
    if (result == 4) {
        result = NandUtil_create(sRksysPath, 0x35);
        if (result == 0) {
            result = NandUtil_open(sRksysPath, &info, 2);
        }
    }
    if (result == 0) {
        offset = 0;
        while (offset < length && result == 0) {
            chunk = 0x2800;
            if (offset + 0x2800 > length) {
                chunk = length - offset;
            }
            result = NandUtil_write(&info, self->saveBuf, chunk, offset);
            offset += chunk;
        }
        int closeResult = NandUtil_close(&info);
        if (closeResult != 0) {
            result = 8;
        } else if (result == 0) {
            result = closeResult;
        }
    }
    return result;
}

extern "C" s32 NandManager_erase(NandManager* self, u32 arg4, s32 arg5)
{
    s32 numFiles = 0;
    s32 numBlocks = 0;
    bool ok = true;
    s32 err;
    u32 checkAns;
    s32 type;

    if (arg5 != 0 || self->busy == 0) {
        self->busy = 1;
    }
    if (arg5 != 0 || self->busy2 == 0) {
        self->busy2 = 1;
    }

    err = NandUtil_getType(sRksysPath, &type);
    if (err == 0) {
        switch (type) {
            case 1:
            case 2:
                err = NandUtil_delete(sRksysPath);
                if (err == 0) {
                    numFiles += 1;
                    numBlocks += 0xaf;
                } else {
                    ok = false;
                }
                break;
            case 0:
                numFiles += 1;
                numBlocks += 0xaf;
                break;
            default:
                err = 8;
                break;
        }
    } else {
        ok = false;
    }

    if (ok) {
        err = NandUtil_getType(sWc24DlPath, &type);
        if (err == 0) {
            switch (type) {
                case 1:
                case 2:
                    err = NandUtil_delete(sWc24DlPath);
                    if (err == 0) {
                        numFiles += 1;
                        numBlocks += 6;
                    } else {
                        ok = false;
                    }
                    break;
                case 0:
                    numFiles += 1;
                    numBlocks += 6;
                    break;
                default:
                    err = 8;
                    ok = false;
                    break;
            }
        } else {
            ok = false;
        }
    }

    if (ok) {
        err = NandUtil_getType(sWc24ScrPath, &type);
        if (err == 0) {
            switch (type) {
                case 1:
                case 2:
                    err = NandUtil_delete(sWc24ScrPath);
                    if (err == 0) {
                        numFiles += 1;
                        numBlocks += 1;
                    } else {
                        ok = false;
                    }
                    break;
                case 0:
                    numFiles += 1;
                    numBlocks += 1;
                    break;
                default:
                    err = 8;
                    ok = false;
                    break;
            }
        } else {
            ok = false;
        }
    }

    if (ok) {
        err = NandUtil_getType(sBannerBinPath, &type);
        if (err == 0) {
            switch (type) {
                case 1:
                case 2:
                    err = NandUtil_delete(sBannerBinPath);
                    if (err == 0) {
                        numFiles += 1;
                        numBlocks += 2;
                    } else {
                        ok = false;
                    }
                    break;
                case 0:
                    numFiles += 1;
                    numBlocks += 2;
                    break;
                default:
                    err = 8;
                    ok = false;
                    break;
            }
        } else {
            ok = false;
        }
    }

    if (ok && numFiles != 0) {
        err = NandUtil_check(numBlocks, numFiles, &checkAns);
        if (err == 0) {
            if (checkAns == 0) {
                self->field18 = 0;
            } else {
                self->field18 = 0;
                if (checkAns & 5) {
                    self->field18 |= 4;
                }
                if (checkAns & 0xa) {
                    self->field18 |= 2;
                }
            }
        } else {
            self->field18 = 1;
        }

        if (self->field18 == 0) {
            err = NandManager_createRKSYS(self, arg4);
            if (err == 0) {
                s32 r = fn_1_162914(System::ptr_Nwc24Manager);
                if (r == 0) {
                    err = 0;
                } else {
                    err = 8;
                    if ((u32)r == 7) {
                        err = 6;
                    }
                }
            }
        } else {
            err = 7;
        }
    }

    self->busy = 0;
    self->busy2 = 0;
    return err;
}

extern "C" s32 NandManager_getBannerType(void* unused, u8* out)
{
    s32 type;
    s32 err = NandUtil_getType(sFullBannerPath, &type);
    *out = 0;
    if (err == 0) {
        if (type == 1) {
            *out = 1;
        }
    }
    return err;
}
