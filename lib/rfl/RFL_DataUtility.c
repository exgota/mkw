#include <RVLFaceLib/RVLFaceLibInternal.h>

#include <string.h>

// For masking out padding when comparing fields
#define PADMASK(t, size) ((t)(~((1 << size) - 1)))
// Padding bitmask constants (see RFLiCharInfo structure)
#define FACELINE_PAD_MASK (PADMASK(u16, 6))
#define HAIR_PAD_MASK (PADMASK(u16, 5))
#define EYE_PAD_MASK (PADMASK(u32, 5))
#define EYEBROW_PAD_MASK (PADMASK(u32, 6))
#define NOSE_PAD_MASK (PADMASK(u16, 3))
#define MOUTH_PAD_MASK (PADMASK(u16, 0))
#define BEARD_PAD_MASK (PADMASK(u16, 0))
#define GLASS_PAD_MASK (PADMASK(u16, 1))
#define MOLE_PAD_MASK (PADMASK(u16, 1))

BOOL RFLiCheckValidInfo(const RFLiCharInfo* info) {
    if (info->faceline.type > RFLi_MAX_FACELINE_TYPE) {
        return FALSE;
    }
    if (info->faceline.color > RFLi_MAX_FACELINE_COLOR) {
        return FALSE;
    }
    if (info->faceline.texture > RFLi_MAX_FACELINE_TEXTURE) {
        return FALSE;
    }

    if (info->hair.type > RFLi_MAX_HAIR_TYPE) {
        return FALSE;
    }
    if (info->hair.color > RFLi_MAX_HAIR_COLOR) {
        return FALSE;
    }
    if (info->hair.flip > TRUE) {
        return FALSE;
    }

    if (info->eye.type > RFLi_MAX_EYE_TYPE) {
        return FALSE;
    }
    if (info->eye.color > RFLi_MAX_EYE_COLOR) {
        return FALSE;
    }
    if (info->eye.scale > RFLi_MAX_EYE_SCALE) {
        return FALSE;
    }
    if (info->eye.rotate > RFLi_MAX_EYE_ROTATE) {
        return FALSE;
    }
    if (info->eye.x > RFLi_MAX_EYE_X) {
        return FALSE;
    }
    if (info->eye.y > RFLi_MAX_EYE_Y) {
        return FALSE;
    }

    if (info->eyebrow.type > RFLi_MAX_EYEBROW_TYPE) {
        return FALSE;
    }
    if (info->eyebrow.color > RFLi_MAX_EYEBROW_COLOR) {
        return FALSE;
    }
    if (info->eyebrow.scale > RFLi_MAX_EYEBROW_SCALE) {
        return FALSE;
    }
    if (info->eyebrow.rotate > RFLi_MAX_EYEBROW_ROTATE) {
        return FALSE;
    }
    if (info->eyebrow.x > RFLi_MAX_EYEBROW_X) {
        return FALSE;
    }
    if (info->eyebrow.y < RFLi_MIN_EYEBROW_Y) {
        return FALSE;
    }
    if (info->eyebrow.y > RFLi_MAX_EYEBROW_Y) {
        return FALSE;
    }

    if (info->nose.type > RFLi_MAX_NOSE_TYPE) {
        return FALSE;
    }
    if (info->nose.scale > RFLi_MAX_NOSE_SCALE) {
        return FALSE;
    }
    if (info->nose.y > RFLi_MAX_NOSE_Y) {
        return FALSE;
    }

    if (info->mouth.type > RFLi_MAX_MOUTH_TYPE) {
        return FALSE;
    }
    if (info->mouth.color > RFLi_MAX_MOUTH_COLOR) {
        return FALSE;
    }
    if (info->mouth.scale > RFLi_MAX_MOUTH_SCALE) {
        return FALSE;
    }
    if (info->mouth.y > RFLi_MAX_MOUTH_Y) {
        return FALSE;
    }

    if (info->beard.mustache > RFLi_MAX_BEARD_MUSTACHE) {
        return FALSE;
    }
    if (info->beard.type > RFLi_MAX_BEARD_TYPE) {
        return FALSE;
    }
    if (info->beard.color > RFLi_MAX_BEARD_COLOR) {
        return FALSE;
    }
    if (info->beard.scale > RFLi_MAX_BEARD_SCALE) {
        return FALSE;
    }
    if (info->beard.y > RFLi_MAX_BEARD_Y) {
        return FALSE;
    }

    if (info->glass.type > RFLi_MAX_GLASS_TYPE) {
        return FALSE;
    }
    if (info->glass.color > RFLi_MAX_GLASS_COLOR) {
        return FALSE;
    }
    if (info->glass.scale > RFLi_MAX_GLASS_SCALE) {
        return FALSE;
    }
    if (info->glass.y > RFLi_MAX_GLASS_Y) {
        return FALSE;
    }

    if (info->mole.type > RFLi_MAX_MOLE_TYPE) {
        return FALSE;
    }
    if (info->mole.scale > RFLi_MAX_MOLE_SCALE) {
        return FALSE;
    }
    if (info->mole.x > RFLi_MAX_MOLE_X) {
        return FALSE;
    }
    if (info->mole.y > RFLi_MAX_MOLE_Y) {
        return FALSE;
    }

#if defined(VERSION_RSPE01_01)
    if (!RFLiIsValidName2(info)) {
        return FALSE;
    }

    if (info->body.height > RFLi_MAX_BODY_HEIGHT) {
        return FALSE;
    }
    if (info->body.build > RFLi_MAX_BODY_BUILD) {
        return FALSE;
    }

    if (info->personal.sex > RFLSex_Female) {
        return FALSE;
    }

    if (!RFLiCheckBirthday(info->personal.bmonth, info->personal.bday)) {
        return FALSE;
    }

    if (info->personal.color >= RFLFavoriteColor_Max) {
        return FALSE;
    }

    if (RFLiIsSpecialID(&info->createID) && !info->personal.localOnly) {
        return FALSE;
    }

#endif

    return TRUE;
}

#if defined(VERSION_RSPE01_01)
BOOL RFLiIsValidOnNAND(const RFLiCharInfo* info) {
    return !RFLiIsTemporaryID(&info->createID);
}
#endif

BOOL RFLiIsSameFaceCore(const RFLiCharInfo* lhs, const RFLiCharInfo* rhs) {
    if ((lhs->eye.rawdata & EYE_PAD_MASK) !=
        (rhs->eye.rawdata & EYE_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->eyebrow.rawdata & EYEBROW_PAD_MASK) !=
        (rhs->eyebrow.rawdata & EYEBROW_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->mouth.rawdata & MOUTH_PAD_MASK) !=
        (rhs->mouth.rawdata & MOUTH_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->beard.rawdata & BEARD_PAD_MASK) !=
        (rhs->beard.rawdata & BEARD_PAD_MASK)) {
        return FALSE;
    }

    // @bug Glasses have no padding bits (this will mask the Y-position LSB)
    // May be a remanant of an older design?
    if ((lhs->glass.rawdata & GLASS_PAD_MASK) !=
        (rhs->glass.rawdata & GLASS_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->mole.rawdata & MOLE_PAD_MASK) !=
        (rhs->mole.rawdata & MOLE_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->nose.rawdata & NOSE_PAD_MASK) !=
        (rhs->nose.rawdata & NOSE_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->hair.rawdata & HAIR_PAD_MASK) !=
        (rhs->hair.rawdata & HAIR_PAD_MASK)) {
        return FALSE;
    }

    if ((lhs->faceline.rawdata & FACELINE_PAD_MASK) !=
        (rhs->faceline.rawdata & FACELINE_PAD_MASK)) {
        return FALSE;
    }

    return TRUE;
}

#pragma legacy_struct_alignment on
static void copyChar2Additional_(RFLAdditionalInfo* dst,
                                 const RFLiCharInfo* src) {
    u8 height;
    u8 build;

    memcpy(dst->name, src->personal.name, sizeof(wchar_t) * RFL_NAME_LEN);
    dst->name[RFL_NAME_LEN] = '\0';

    memcpy(dst->creator, src->personal.creator,
           sizeof(wchar_t) * RFL_CREATOR_LEN);
    // @bug Copy paste error
    dst->name[RFL_CREATOR_LEN] = '\0';

    dst->sex = src->personal.sex;

#if defined(VERSION_RSPE01_01)
    if (RFLiCheckBirthday(src->personal.bmonth, src->personal.bday)) {
        ((volatile RFLAdditionalInfo*)dst)->bmonth = src->personal.bmonth;
        dst->bday = src->personal.bday;
    } else {
        dst->bmonth = 0;
        dst->bday = 0;
    }
#endif

    dst->color = src->personal.color;
    dst->favorite = src->personal.favorite;

    height = src->body.height;
    build = src->body.build;

    // @bug Max height is 128, not 127
    if (height > RFLi_MAX_BODY_HEIGHT - 1) {
        height = RFLi_MAX_BODY_HEIGHT - 1;
    }
    // @bug Max build is 128, not 127
    if (build > RFLi_MAX_BODY_BUILD - 1) {
        build = RFLi_MAX_BODY_BUILD - 1;
    }

    dst->height = height;
    dst->build = build;
    memcpy(&dst->createID, &src->createID, sizeof(RFLCreateID));
    dst->reserved = 0;
    dst->skinColor = RFLiGetFacelineColor(src);
}
#pragma legacy_struct_alignment off

static BOOL isSameName_(const wchar_t* a, const wchar_t* b) {
    int i;
    BOOL ret = TRUE;
    for (i = 0; i < RFL_NAME_LEN + 1; i++) {
        if (a[i] != b[i]) {
            ret = FALSE;
            break;
        }
        if (a[i] == L'\0') {
            break;
        }
    }
    return ret;
}

static BOOL isSameColor_(const GXColor* a, const GXColor* b) {
    BOOL ret = TRUE;
    const u8* p1 = (const u8*)a;
    const u8* p2 = (const u8*)b;
    int i;
    for (i = 0; i < (int)sizeof(GXColor); i++, p1++, p2++) {
        if (*p1 != *p2) {
            ret = FALSE;
            break;
        }
    }
    return ret;
}

BOOL RFL_iCheckValidRaw(const void* data);
BOOL RFL_checkValidRaw(const void* data);

s32 fn_800CB010(u32 flag, u32* outDiff, const RFLiCharInfo* info1,
                const RFLiCharInfo* info2, const RFLAdditionalInfo* addi1,
                const RFLAdditionalInfo* addi2) {
    u32 diff = 0;

    if ((flag & 0x001) && !RFLiIsSameFaceCore(info1, info2)) {
        diff |= 0x001;
    }
    if ((flag & 0x002) && !isSameName_(addi1->name, addi2->name)) {
        diff |= 0x002;
    }
    if ((flag & 0x004) && !isSameName_(addi1->creator, addi2->creator)) {
        diff |= 0x004;
    }
    if ((flag & 0x008) && !RFLiIsSameID(&addi1->createID, &addi2->createID)) {
        diff |= 0x008;
    }
    if ((flag & 0x010) && addi1->sex != addi2->sex) {
        diff |= 0x010;
    }
    if ((flag & 0x020) && addi1->bmonth != addi2->bmonth) {
        diff |= 0x020;
    }
    if ((flag & 0x040) && addi1->bday != addi2->bday) {
        diff |= 0x040;
    }
    if ((flag & 0x080) && addi1->color != addi2->color) {
        diff |= 0x080;
    }
    if ((flag & 0x100) && addi1->height != addi2->height) {
        diff |= 0x100;
    }
    if ((flag & 0x200) && addi1->build != addi2->build) {
        diff |= 0x200;
    }
    if ((flag & 0x400) && !isSameColor_(&addi1->skinColor, &addi2->skinColor)) {
        diff |= 0x400;
    }

    if (outDiff != NULL) {
        *outDiff = diff;
    }

    return diff != 0;
}

s32 fn_800CB2B0(u32 flag, u32* outDiff, RFLDataSource src1, RFLMiddleDB* db1,
                u16 idx1, RFLDataSource src2, RFLMiddleDB* db2, u16 idx2) {
    RFLiCharInfo info1;
    RFLiCharInfo info2;
    RFLAdditionalInfo addi1;
    RFLAdditionalInfo addi2;

    *outDiff = 0;

    if (RFLiPickupCharInfo(&info1, src1, db1, idx1) != RFLErrcode_Success) {
        return 2;
    }
    if (RFLGetAdditionalInfo(&addi1, src1, db1, idx1) != RFLErrcode_Success) {
        return 2;
    }
    if (RFLiPickupCharInfo(&info2, src2, db2, idx2) != RFLErrcode_Success) {
        return 3;
    }
    if (RFLGetAdditionalInfo(&addi2, src2, db2, idx2) != RFLErrcode_Success) {
        return 3;
    }

    return fn_800CB010(flag, outDiff, &info1, &info2, &addi1, &addi2);
}

s32 fn_800CB3E0(u32 flag, u32* outDiff, const void* store1,
                const void* store2) {
    RFLiCharInfo info1;
    RFLiCharInfo info2;
    RFLAdditionalInfo addi1;
    RFLAdditionalInfo addi2;

    *outDiff = 0;

    if (store1 == NULL) {
        return 2;
    }
    if (store2 == NULL) {
        return 3;
    }
    if (!RFL_checkValidRaw(store1)) {
        return 2;
    }
    RFLiConvertRaw2Info((const RFLiCharData*)store1, &info1);
    copyChar2Additional_(&addi1, &info1);

    if (!RFL_checkValidRaw(store2)) {
        return 3;
    }
    RFLiConvertRaw2Info((const RFLiCharData*)store2, &info2);
    copyChar2Additional_(&addi2, &info2);

    return fn_800CB010(flag, outDiff, &info1, &info2, &addi1, &addi2);
}

s32 fn_800CB550(u32 flag, u32* outDiff, const void* store1, RFLDataSource src2,
                RFLMiddleDB* db2, u16 idx2) {
    RFLiCharInfo info1;
    RFLiCharInfo info2;
    RFLAdditionalInfo addi1;
    RFLAdditionalInfo addi2;

    *outDiff = 0;

    if (store1 == NULL) {
        return 2;
    }
    if (!RFL_checkValidRaw(store1)) {
        return 2;
    }
    RFLiConvertRaw2Info((const RFLiCharData*)store1, &info1);
    copyChar2Additional_(&addi1, &info1);

    if (RFLiPickupCharInfo(&info2, src2, db2, idx2) != RFLErrcode_Success) {
        return 3;
    }
    if (RFLGetAdditionalInfo(&addi2, src2, db2, idx2) != RFLErrcode_Success) {
        return 3;
    }

    return fn_800CB010(flag, outDiff, &info1, &info2, &addi1, &addi2);
}

RFLErrcode RFLiPickupCharInfo(RFLiCharInfo* info, RFLDataSource source,
                              RFLMiddleDB* db, u16 index) {
    RFLErrcode err;

    if (!RFLAvailable()) {
        return RFLErrcode_NotAvailable;
    }

    switch (source) {
    case RFLDataSource_Official: {
        err = RFLiGetCharInfo(info, index);
        break;
    }

    case RFLDataSource_Controller1:
    case RFLDataSource_Controller2:
    case RFLDataSource_Controller3:
    case RFLDataSource_Controller4: {
        if (RFLiGetControllerData(info, source - RFLDataSource_Controller1,
                                  (u8)index, FALSE)) {
            err = RFLErrcode_Success;
        } else {
            err = RFLErrcode_Broken;
        }
        break;
    }

    case RFLDataSource_Middle: {
        if (RFLiGetCharInfoMiddleDB(info, db, index)) {
            err = RFLErrcode_Success;
        } else {
            err = RFLErrcode_Broken;
        }
        break;
    }

    case RFLDataSource_Default: {
        RFLiGetDefaultData(info, index);
        err = RFLErrcode_Success;
        break;
    }

    default: {
        break;
    }
    }

    if (err == RFLErrcode_Success) {
        if (!RFLiIsValidID(&info->createID)) {
            err = RFLErrcode_Broken;
        } else if (!RFLiCheckValidInfo(info)) {
            err = RFLErrcode_Broken;
        }
    }

    return err;
}

RFLErrcode RFLGetAdditionalInfo(RFLAdditionalInfo* addi, RFLDataSource source,
                                RFLMiddleDB* db, u16 index) {
    RFLiCharInfo info;
    RFLErrcode err;

    err = RFLiPickupCharInfo(&info, source, db, index);
    if (err == RFLErrcode_Success) {
        copyChar2Additional_(addi, &info);
    }

    return err;
}

BOOL RFL_iCheckValidRaw(const void* data) {
    RFLiCharInfo info;

    if (RFLiCalculateCRC(data, 0x4C) != 0) {
        return FALSE;
    }

    RFLiConvertRaw2Info((const RFLiCharData*)data, &info);
    return !RFLiIsValidOnNAND(&info) ? FALSE : RFLiCheckValidInfo(&info);
}

BOOL RFL_checkValidRaw(const void* data) {
    RFLiCharInfo info;

    if (RFLiCalculateCRC(data, 0x4C) != 0) {
        return FALSE;
    }

    RFLiConvertRaw2Info((const RFLiCharData*)data, &info);
    return RFLiIsValidOnNAND(&info) ? RFLiCheckValidInfo(&info) : FALSE;
}

#if defined(VERSION_RSPE01_01)
BOOL RFLiCheckBirthday(u8 month, u8 day) {
    // (One-indexed)
    static const u8 scDayMax[12 + 1] = {0,  31, 29, 31, 30, 31, 30,
                                        31, 31, 30, 31, 30, 31};

    if (month == 0 && day != 0) {
        return FALSE;
    }

    if (month != 0 && day == 0) {
        return FALSE;
    }

    if (month > 12 || day > 31) {
        return FALSE;
    }

    return day <= scDayMax[month];
}
#endif
