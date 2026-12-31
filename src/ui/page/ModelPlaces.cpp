#include <rk_types.h>

// The table with the positions of the character and kart models in the menus.

struct ModelPlace {
    f32 mX, mY;
    f32 mScale;
}; // 0xc

// Where the models stand in their pictures.
struct ModelPlaces {
    ModelPlace mPlaces[2][10][9][3]; // [4:3 or 16:9][line][layout of the menu][model]
    u8 mLines[48];                   // 0x1950: which of the ten lines a character uses
}; // 0x1980

#define setPlace ModelRendererValues_setValues
extern "C" void setPlace(ModelPlace* place, f32 x, f32 y, f32 scale);

// The model stands in the middle in its normal size.
#define CENTER_LAYOUT(aspect, line, layout)                                 \
    setPlace(&places->mPlaces[aspect][line][layout][0], 0.0f, 0.0f, 1.0f); \
    setPlace(&places->mPlaces[aspect][line][layout][1], 0.0f, 0.0f, 1.0f); \
    setPlace(&places->mPlaces[aspect][line][layout][2], 0.0f, 0.0f, 1.0f)

#define CENTER_LINE(aspect, line)   \
    CENTER_LAYOUT(aspect, line, 0); \
    CENTER_LAYOUT(aspect, line, 1); \
    CENTER_LAYOUT(aspect, line, 2); \
    CENTER_LAYOUT(aspect, line, 3); \
    CENTER_LAYOUT(aspect, line, 4); \
    CENTER_LAYOUT(aspect, line, 5); \
    CENTER_LAYOUT(aspect, line, 6); \
    CENTER_LAYOUT(aspect, line, 7); \
    CENTER_LAYOUT(aspect, line, 8)

// Eight characters use the first line.
#define USE_FIRST_LINE(character)       \
    places->mLines[(character) + 0] = 0; \
    places->mLines[(character) + 1] = 0; \
    places->mLines[(character) + 2] = 0; \
    places->mLines[(character) + 3] = 0; \
    places->mLines[(character) + 4] = 0; \
    places->mLines[(character) + 5] = 0; \
    places->mLines[(character) + 6] = 0; \
    places->mLines[(character) + 7] = 0

// ModelPlaces::init: only the first line of each shape has real positions, and every character uses it.
extern "C" void ModelRendererValuesHolder_init(ModelPlaces* places) {
    // 4:3
    setPlace(&places->mPlaces[0][0][0][0], -190.0f, 0.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][0][1], -105.0f, 45.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][0][2], -200.0f, 60.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][1][0], -195.0f, 95.0f, 0.75f);
    setPlace(&places->mPlaces[0][0][1][1], 103.0f, 125.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][1][2], -195.0f, 115.0f, 0.85f);
    setPlace(&places->mPlaces[0][0][2][0], -195.0f, -60.0f, 0.75f);
    setPlace(&places->mPlaces[0][0][2][1], 103.0f, -55.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][2][2], -195.0f, -45.0f, 0.85f);
    setPlace(&places->mPlaces[0][0][3][0], -222.0f, 95.0f, 0.6f);
    setPlace(&places->mPlaces[0][0][3][1], -115.0f, 115.0f, 0.8f);
    setPlace(&places->mPlaces[0][0][3][2], -245.0f, 105.0f, 0.5f);
    setPlace(&places->mPlaces[0][0][4][0], 222.0f, 95.0f, 0.6f);
    setPlace(&places->mPlaces[0][0][4][1], 115.0f, 115.0f, 0.75f);
    setPlace(&places->mPlaces[0][0][4][2], 245.0f, 105.0f, 0.5f);
    setPlace(&places->mPlaces[0][0][5][0], -222.0f, -75.0f, 0.6f);
    setPlace(&places->mPlaces[0][0][5][1], -115.0f, -40.0f, 0.8f);
    setPlace(&places->mPlaces[0][0][5][2], -245.0f, -55.0f, 0.5f);
    setPlace(&places->mPlaces[0][0][6][0], 222.0f, -75.0f, 0.6f);
    setPlace(&places->mPlaces[0][0][6][1], 115.0f, -40.0f, 0.8f);
    setPlace(&places->mPlaces[0][0][6][2], 245.0f, -55.0f, 0.5f);
    setPlace(&places->mPlaces[0][0][7][0], -190.0f, 0.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][7][1], -120.0f, 60.0f, 1.2f);
    setPlace(&places->mPlaces[0][0][7][2], -200.0f, 60.0f, 1.0f);
    setPlace(&places->mPlaces[0][0][8][0], 0.0f, -15.4f, 1.0f);
    setPlace(&places->mPlaces[0][0][8][1], 0.0f, -2.2f, 1.0f);
    setPlace(&places->mPlaces[0][0][8][2], -150.0f, 135.0f, 0.6f);
    CENTER_LINE(0, 1);
    CENTER_LINE(0, 2);
    CENTER_LINE(0, 3);
    CENTER_LINE(0, 4);
    CENTER_LINE(0, 5);
    CENTER_LINE(0, 6);
    CENTER_LINE(0, 7);
    CENTER_LINE(0, 8);
    CENTER_LINE(0, 9);

    // 16:9
    setPlace(&places->mPlaces[1][0][0][0], -190.0f, 0.0f, 1.0f);
    setPlace(&places->mPlaces[1][0][0][1], -120.0f, 50.0f, 1.2f);
    setPlace(&places->mPlaces[1][0][0][2], -160.0f, 60.0f, 1.2f);
    setPlace(&places->mPlaces[1][0][1][0], -195.0f, 95.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][1][1], 103.0f, 115.0f, 1.0f);
    setPlace(&places->mPlaces[1][0][1][2], -175.0f, 120.0f, 0.85f);
    setPlace(&places->mPlaces[1][0][2][0], -195.0f, -60.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][2][1], 103.0f, -55.0f, 1.0f);
    setPlace(&places->mPlaces[1][0][2][2], -175.0f, -45.0f, 0.85f);
    setPlace(&places->mPlaces[1][0][3][0], -240.0f, 95.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][3][1], -115.0f, 115.0f, 0.8f);
    setPlace(&places->mPlaces[1][0][3][2], -240.0f, 95.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][4][0], 240.0f, 95.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][4][1], 115.0f, 115.0f, 0.8f);
    setPlace(&places->mPlaces[1][0][4][2], 240.0f, 95.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][5][0], -240.0f, -60.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][5][1], -115.0f, -40.0f, 0.8f);
    setPlace(&places->mPlaces[1][0][5][2], -240.0f, -60.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][6][0], 240.0f, -60.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][6][1], 115.0f, -40.0f, 0.8f);
    setPlace(&places->mPlaces[1][0][6][2], 240.0f, -60.0f, 0.75f);
    setPlace(&places->mPlaces[1][0][7][0], -190.0f, 0.0f, 1.0f);
    setPlace(&places->mPlaces[1][0][7][1], -160.0f, 60.0f, 1.2f);
    setPlace(&places->mPlaces[1][0][7][2], -160.0f, 60.0f, 1.2f);
    setPlace(&places->mPlaces[1][0][8][0], 0.0f, 0.0f, 0.5f);
    setPlace(&places->mPlaces[1][0][8][1], 0.0f, 0.0f, 0.5f);
    setPlace(&places->mPlaces[1][0][8][2], -130.0f, 115.0f, 0.6f);
    CENTER_LINE(1, 1);
    CENTER_LINE(1, 2);
    CENTER_LINE(1, 3);
    CENTER_LINE(1, 4);
    CENTER_LINE(1, 5);
    CENTER_LINE(1, 6);
    CENTER_LINE(1, 7);
    CENTER_LINE(1, 8);
    CENTER_LINE(1, 9);

    USE_FIRST_LINE(0);
    USE_FIRST_LINE(8);
    USE_FIRST_LINE(16);
    USE_FIRST_LINE(24);
    USE_FIRST_LINE(32);
    USE_FIRST_LINE(40);
}

void setPlace(ModelPlace* place, f32 x, f32 y, f32 scale) {
    place->mX = x;
    place->mY = y;
    place->mScale = scale;
}
