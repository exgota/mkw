#include <rk_types.h>

struct SectionMgr {
    int* section;
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;

static const char characterPane0[] __attribute__((aligned(4))) = "cha_01_mario";
static const char characterPane1[] __attribute__((aligned(4))) = "cha_19_baby_p";
static const char characterPane2[] __attribute__((aligned(4))) = "cha_13_waluiji";
static const char characterPane3[] __attribute__((aligned(4))) = "cha_04_koopa";
static const char characterPane4[] __attribute__((aligned(4))) = "cha_18_baby_d";
static const char characterPane5[] __attribute__((aligned(4))) = "cha_17_karon";
static const char characterPane6[] __attribute__((aligned(4))) = "cha_09_baby_m";
static const char characterPane7[] __attribute__((aligned(4))) = "cha_02_luiji";
static const char characterPane8[] __attribute__((aligned(4))) = "cha_23_kinopio";
static const char characterPane9[] __attribute__((aligned(4))) = "cha_05_donky";
static const char characterPane10[] __attribute__((aligned(4))) = "cha_11_yoshi";
static const char characterPane11[] __attribute__((aligned(4))) = "cha_12_wario";
static const char characterPane12[] __attribute__((aligned(4))) = "cha_10_baby_l";
static const char characterPane13[] __attribute__((aligned(4))) = "cha_24_kinopiko";
static const char characterPane14[] __attribute__((aligned(4))) = "cha_16_noko";
static const char characterPane15[] __attribute__((aligned(4))) = "cha_07_daisy";
static const char characterPane16[] __attribute__((aligned(4))) = "cha_14_peach";
static const char characterPane17[] __attribute__((aligned(4))) = "cha_08_catherine";
static const char characterPane18[] __attribute__((aligned(4))) = "cha_06_didy";
static const char characterPane19[] __attribute__((aligned(4))) = "cha_22_teresa";
static const char characterPane20[] __attribute__((aligned(8))) = "cha_03_koopa_jr";
static const char characterPane21[] __attribute__((aligned(4))) = "cha_25_h_koopa";
static const char characterPane22[] __attribute__((aligned(4))) = "cha_30_funky";
static const char characterPane23[] __attribute__((aligned(4))) = "cha_31_rosetta";
static const char characterPane24[] __attribute__((aligned(4))) = "cha_27_mii_a";
static const char characterPane25[] __attribute__((aligned(4))) = "cha_27_mii_a";
static const char characterPane26[] __attribute__((aligned(4))) = "cha_28_mii_b";
static const char characterPane27[] __attribute__((aligned(4))) = "cha_28_mii_b";
static const char characterPane28[] __attribute__((aligned(4))) = "cha_29_mii_c";
static const char characterPane29[] __attribute__((aligned(4))) = "cha_29_mii_c";
static const char characterPane30[] __attribute__((aligned(4))) = "cha_27_mii_a";
static const char characterPane31[] __attribute__((aligned(4))) = "cha_27_mii_a";
static const char characterPane32[] __attribute__((aligned(4))) = "cha_28_mii_b";
static const char characterPane33[] __attribute__((aligned(4))) = "cha_28_mii_b";
static const char characterPane34[] __attribute__((aligned(4))) = "cha_29_mii_c";
static const char characterPane35[] __attribute__((aligned(4))) = "cha_29_mii_c";
static const char characterPane36[] __attribute__((aligned(4))) = "cha_27_mii_a";
static const char characterPane37[] __attribute__((aligned(4))) = "cha_27_mii_a";
static const char characterPane38[] __attribute__((aligned(4))) = "cha_28_mii_b";
static const char characterPane39[] __attribute__((aligned(4))) = "cha_28_mii_b";
static const char characterPane40[] __attribute__((aligned(4))) = "cha_29_mii_c";
static const char characterPane41[] __attribute__((aligned(4))) = "cha_29_mii_c";
static const char characterPane45[] __attribute__((aligned(4))) = "cha_14_peach";
static const char characterPane46[] __attribute__((aligned(4))) = "cha_14_peach";
static const char characterPane47[] __attribute__((aligned(4))) = "cha_14_peach";
static const char* const characterPanes[] = {
    characterPane0, characterPane1, characterPane2, characterPane3,
    characterPane4, characterPane5, characterPane6, characterPane7,
    characterPane8, characterPane9, characterPane10, characterPane11,
    characterPane12, characterPane13, characterPane14, characterPane15,
    characterPane16, characterPane17, characterPane18, characterPane19,
    characterPane20, characterPane21, characterPane22, characterPane23,
    characterPane24, characterPane25, characterPane26, characterPane27,
    characterPane28, characterPane29, characterPane30, characterPane31,
    characterPane32, characterPane33, characterPane34, characterPane35,
    characterPane36, characterPane37, characterPane38, characterPane39,
    characterPane40, characterPane41, 0, 0,
    0, characterPane45, characterPane46, characterPane47,
};

static const char itemPane0[] __attribute__((aligned(4))) = "kame_green";
static const char itemPane1[] __attribute__((aligned(4))) = "kame_red";
static const char itemPane2[] __attribute__((aligned(4))) = "banana";
static const char itemPane3[] __attribute__((aligned(4))) = "dummybox";
static const char itemPane4[] __attribute__((aligned(4))) = "kinoko";
static const char itemPane5[] __attribute__((aligned(4))) = "kinoko_3";
static const char itemPane6[] __attribute__((aligned(4))) = "bomb_hei";
static const char itemPane7[] __attribute__((aligned(4))) = "kame_wing";
static const char itemPane8[] __attribute__((aligned(4))) = "thunder";
static const char itemPane9[] __attribute__((aligned(4))) = "star";
static const char itemPane10[] __attribute__((aligned(4))) = "GoldenKinoko";
static const char itemPane11[] __attribute__((aligned(4))) = "kinoko_big";
static const char itemPane12[] __attribute__((aligned(4))) = "gesso";
static const char itemPane13[] __attribute__((aligned(4))) = "pow";
static const char itemPane14[] __attribute__((aligned(4))) = "thunder_c";
static const char itemPane15[] __attribute__((aligned(4))) = "killer";
static const char itemPane16[] __attribute__((aligned(4))) = "kame_green_3";
static const char itemPane17[] __attribute__((aligned(4))) = "kame_red_3";
static const char itemPane18[] __attribute__((aligned(4))) = "banana_3";
static const char* const itemPanes[] = {
    itemPane0, itemPane1, itemPane2, itemPane3,
    itemPane4, itemPane5, itemPane6, itemPane7,
    itemPane8, itemPane9, itemPane10, itemPane11,
    itemPane12, itemPane13, itemPane14, itemPane15,
    itemPane16, itemPane17, itemPane18, 0,
    0,
};

static const char cupPane0[] __attribute__((aligned(4))) = "icon_03_kinoko";
static const char cupPane1[] __attribute__((aligned(4))) = "icon_02_flower";
static const char cupPane2[] __attribute__((aligned(4))) = "icon_07_star";
static const char cupPane3[] __attribute__((aligned(4))) = "icon_06_oukan";
static const char cupPane4[] __attribute__((aligned(4))) = "icon_05_koura";
static const char cupPane5[] __attribute__((aligned(4))) = "icon_01_banana";
static const char cupPane6[] __attribute__((aligned(4))) = "icon_04_konoha";
static const char cupPane7[] __attribute__((aligned(4))) = "icon_00_thunder";
static const char* const cupPanes[] = {
    cupPane0, cupPane1, cupPane2, cupPane3,
    cupPane4, cupPane5, cupPane6, cupPane7,
};

static const char battleCupPane0[] __attribute__((aligned(4))) = "Picture_01";
static const char battleCupPane1[] __attribute__((aligned(4))) = "Picture_00";
static const char* const battleCupPanes[] = {
    battleCupPane0, battleCupPane1,
};

const char* getCharacterPane(int character) {
    if (character == -1)
        return 0;
    return characterPanes[character];
}

const char* GetItemIconPaneName_80860AF0(int item, int count) {
    if (item == 5) {
        switch (count) {
        case 1: return "kinoko";
        case 2: return "kinoko_2";
        case 3: return "kinoko_3";
        }
    }
    return itemPanes[item];
}

const char* GetCupIconPaneName(int cup) {
    long index = cup;
    if (cup >= 0 && index < 8)
        return cupPanes[cup];
    return "icon_08_hatena";
}

const char* fn_1_3507D4(int cup) {
    long index = cup;
    if (cup >= 0 && index < 8)
        return cupPanes[cup];
    return "icon_08_hatena";
}

const char* GetBattleCupIconPaneName(int cup) {
    long index = cup;
    if (cup >= 0 && index < 2)
        return battleCupPanes[cup];
    return "icon_08_hatena";
}

const char* fn_1_35083C(int vehicle, int team) {
    switch ((s32)(u32)*sInstance__Q22UI10SectionMgr->section) {
    case 0x55 ... 0x57:
    case 0x5b ... 0x5d:
    case 0x83 ... 0x84:
        switch (vehicle) {
        case 0: return "S_Kart_GRAY";
        case 1: return "M_Kart_GRAY";
        case 2: return "L_Kart_GRAY";
        case 18: return "S_Bike_GRAY";
        case 19: return "M_Bike_GRAY";
        case 20: return "L_Bike_GRAY";
        }
        break;
    }
    switch (team) {
    case 0:
        switch (vehicle) {
        case 0: return "S_Kart_Red";
        case 1: return "M_Kart_Red";
        case 2: return "L_Kart_Red";
        case 18: return "S_Bike_Red";
        case 19: return "M_Bike_Red";
        case 20: return "L_Bike_Red";
        }
        break;
    case 1:
        switch (vehicle) {
        case 0: return "S_Kart_Blue";
        case 1: return "M_Kart_Blue";
        case 2: return "L_Kart_Blue";
        case 18: return "S_Bike_Blue";
        case 19: return "M_Bike_Blue";
        case 20: return "L_Bike_Blue";
        }
        break;
    }
    return 0;
}

const char* GetMapIconPaneName(int object) {
    switch (object) {
    case 0x18: return "cha_44_start";
    case 0xeb: return "cha_32_wanwan";
    case 0xf1: return "cha_33_dossun";
    case 0xf2: return "cha_34_hanachan";
    case 0x1a3: return "cha_37_begoman";
    case 0x1ab: return "cha_35_sambohead";
    case 0x1ac: return "cha_36_sambobody";
    case 0x1f5:
    case 0x1f6:
    case 0x1fa: return "cha_46_kinoko";
    case 0x17b:
    case 0x2f2: return "cha_45_fence";
    default: return 0;
    }
}
}
