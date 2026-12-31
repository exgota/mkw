typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

struct BitRotator {
    u32 mask;
    u32 bit;
};

struct OSCalendarTime {
    s32 sec;
    s32 min;
    s32 hour;
    s32 mday;
    s32 mon;
    s32 year;
    s32 wday;
    s32 yday;
    s32 msec;
    s32 usec;
};

extern "C" const u32 lbl_1_rodata_19EC[33];
extern "C" u32 OSGetTick();
extern "C" s64 OSGetTime();
extern "C" void OSTicksToCalendarTime(s64 ticks, OSCalendarTime* td);

extern "C" s32 lbl_1_bss_4178;
extern "C" char lbl_1_data_13F4[];
extern "C" char lbl_1_data_1428[];

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

extern "C" void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
extern "C" void GXSetProjection(Mtx44 m, int type);
extern "C" void PSMTXIdentity(Mtx m);
extern "C" void GXLoadPosMtxImm(Mtx m, u32 id);
extern "C" void GXSetCurrentMtx(u32 id);
extern "C" void Panic(const char* file, int line, const char* fmt, ...);

static inline bool isValidPointer(const void* ptr) {
    u32 p = (u32)ptr;
    return (p & 0xFF000000) == 0x80000000 ||
           (p & 0xFF800000) == 0x81000000 ||
           (p & 0xF8000000) == 0x90000000 ||
           (p & 0xFF000000) == 0xC0000000 ||
           (p & 0xFF800000) == 0xC1000000 ||
           (p & 0xF8000000) == 0xD0000000 ||
           (p & 0xFFFFC000) == 0xE0000000;
}

namespace nw4r {
namespace ut {
class CharWriter {
public:
    void SetFontSize(f32 width, f32 height);
    void SetupGX();
    void SetCursor(f32 x, f32 y) {
        if (!isValidPointer(this)) {
            Panic(lbl_1_data_1428, 0xF9, lbl_1_data_13F4, this);
        }
        cursorX = x;
        cursorY = y;
    }
    u8 pad00[0x2C];
    f32 cursorX;
    f32 cursorY;
};
} // namespace ut
} // namespace nw4r

extern "C" void fn_1_40194(nw4r::ut::CharWriter* writer)
{
    Mtx44 proj;
    Mtx view;
    f32 n = 0.0f;
    f32 f = 1.0f;
    if (lbl_1_bss_4178 == 0) {
        C_MTXOrtho(proj, n, 480.0f, n, 640.0f, n, f);
        GXSetProjection(proj, 1);
    }
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    writer->SetFontSize(16.0f, 18.0f);
    writer->SetupGX();
    writer->SetCursor(30.0f, 30.0f);
}

extern "C" const u32 lbl_1_rodata_19EC[33] = {
    0x00000000, 0x80000000, 0xC0000000, 0xE0000000, 0xF0000000, 0xF8000000, 0xFC000000, 0xFE000000,
    0xFF000000, 0xFF800000, 0xFFC00000, 0xFFE00000, 0xFFF00000, 0xFFF80000, 0xFFFC0000, 0xFFFE0000,
    0xFFFF0000, 0xFFFF8000, 0xFFFFC000, 0xFFFFE000, 0xFFFFF000, 0xFFFFF800, 0xFFFFFC00, 0xFFFFFE00,
    0xFFFFFF00, 0xFFFFFF80, 0xFFFFFFC0, 0xFFFFFFE0, 0xFFFFFFF0, 0xFFFFFFF8, 0xFFFFFFFC, 0xFFFFFFFE,
    0xFFFFFFFF,
};

extern "C" void fn_1_40334()
{
}

extern "C" void BitRotator_construct(BitRotator* rotator, s32 n)
{
    rotator->mask = lbl_1_rodata_19EC[n];
    rotator->bit = 0x80000000;
}

extern "C" void BitRotator_update(BitRotator* rotator)
{
    u32 bit = rotator->bit >> 1;
    u32 masked = bit & rotator->mask;
    rotator->bit = masked ? masked : 0x80000000;
}

extern "C" u32 report__Q24Util10ScopeTimerFv()
{
    return OSGetTick();
}

extern "C" void GetHour(s32* hour, s32* min, s32* sec)
{
    OSCalendarTime td;
    OSTicksToCalendarTime(OSGetTime(), &td);
    if (hour)
        *hour = td.hour;
    if (min)
        *min = td.min;
    if (sec)
        *sec = td.sec;
}

#pragma legacy_struct_alignment off
extern "C" const f32 lbl_1_rodata_1A70[4] = {0.0f, 30.0f, 30.0f, 0.0f};
extern "C" const f32* lbl_1_data_13F0 = lbl_1_rodata_1A70;
extern "C" char lbl_1_data_13F4[] = "NW4R:Pointer Error\nthis(=%p) is not valid pointer.";
extern "C" char lbl_1_data_1428[] = "CharWriter.h";
