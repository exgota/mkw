#include <rk_types.h>
#include <rvl/gx/gx.h>

struct Color : public GXColor {
    inline Color(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
};

static Color sColor0(0x22, 0x22, 0x22, 0xAA);
static Color sColor1(0xFF, 0x66, 0x33, 0x55);
static Color sColor2(0x88, 0x88, 0xFF, 0x55);
