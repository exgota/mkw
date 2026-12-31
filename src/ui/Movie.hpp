#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Movie.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <system/MovieManager.hpp>
#include <ui/UITypes.hpp>

namespace UI {

class Page;

class MoviePaneHandler {
public:
    MoviePaneHandler(); //805fb820
    ~MoviePaneHandler(); //805fb850
    void init(const nw4r::lyt::Picture& pane); //805fb890
    void crop(const nw4r::ut::Rect& rect); //805fb99c
    void crop(f32 left, f32 top, f32 right, f32 bottom); //805fba68
    void draw(const nw4r::lyt::DrawInfo& info); //805fbb60

    nw4r::lyt::Picture* mPane; //0
    EGG::Vector2f mTopLeftPosition;
    EGG::Vector2f mBottomRightPosition;
    bool mIs43RatioInMenu; //0x14
    u8 padding[3];
    class Initializer;
};//0x18

class MoviePlayer { //DO MGR FUNCS  
public:
    MoviePlayer(); //805fcd40
    ~MoviePlayer(); //805fcd90
    void init(); //805fcde8
    void quit(); //805fcdec
    void update(); //805fce7c
    void prepare(const char** thpPaths, u32 thpCount, PtmfHolderBase_1A<void, u32>* onMoviePrepared, bool r7); //805fd0a8
    void close(); //805fd398
    const THPTexture* getTHPTexture() const; //805fd3e0
    bool isPlaying() const; //805fd3fc
    void pause(); //805fd438
    void play(); //805fd454
    u32 getCurTextureIdx() const; //805fd470
    void reprepare(); //805fd478

    System::MovieManager mMovieManager; //0x0
    THPTexture mCurTextureInfo; //0xb4
    bool mIsValid; //0xc4 has curTHPTextureInfo essentially, but that'll only happen if aa texture has successfully been read and played
    u8 padding[3];
    const char* mThpPaths[8]; //0xc8
    s32 mThpCount; //0xe8 8 max
    bool mR7PrepareArg; //0xec
    u8 padding2[3];
    PtmfHolderBase_1A<void, u32>* mOnMoviePrepared; //0xF0
    s32 mCurThpIdx; //0xf4 init at -1
    s32 mCurTextureIdx; //0xf8 very unsure
    bool mIsPaused; //0xfc
    u8 padding3[3];
}; //total size 0x100
static_assert(sizeof(MoviePlayer) == 0x100);

} // namespace UI
