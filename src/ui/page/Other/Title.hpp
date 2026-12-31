#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Title.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Menu/CtrlMenuPressStart.hpp>
#include <ui/layout/ControlLoader.hpp>

namespace UI {

//! The pictures that the title screen can show.
enum TitlePicture {
  TITLE_PICTURE_MARIO_1,
  TITLE_PICTURE_MARIO_2,
  TITLE_PICTURE_PEACH,
  TITLE_PICTURE_LUIGI,
  TITLE_PICTURE_BOWSER,
  TITLE_PICTURE_COUNT,
};

//! The picture of the title screen.
class TitleImage : public LayoutUIControl {
public:
  enum {
    ANIMATION_HIDDEN,
    ANIMATION_FADE_IN,
    ANIMATION_SHOWN,
    ANIMATION_FADE_OUT,
  };

  TitleImage();                             // 8063a598
  ~TitleImage() override;                   // 8063a5d4
  void initSelf() override;                 // 8063a6cc
  NW4R_UT_RTTI_DECL(TitleImage);            // 8063c3a0
  const char* getTypeName() const override; // 8063a58c

  void load();                              // 8063a62c
  void fadeIn();                            // 8063a704
  void show();                              // 8063a7b4
  void fadeOut();                           // 8063a7ec
  void hide();                              // 8063a89c
  //! Shows one of the characters once the mirror mode is unlocked. Before that, it is always Mario
  //! and Luigi.
  void setPicture(bool isMirrorUnlocked, s32 picture); // 8063a8d4
};
static_assert(sizeof(TitleImage) == 0x174);

namespace Pages {

//! The title screen. Goes on to the main menu, or to the movie or a demo race if nobody presses
//! anything until the music is over.
class Title : public Page { // ID 0x57
public:
  static const PageId id = PAGE_TITLE;

  Title();                                  // 8063aa08
  ~Title() override;                        // 8063aae4
  NW4R_UT_RTTI_DECL(Title);                 // 8063c3ac
  PageId getNextPage() const override { return mNextPageId; } // 8063c398
  void onInit() override;                   // 8063ab6c
  void onDispose() override;                // 8063ad60
  void onActivate() override;               // 8063ad64
  void beforeEntranceAnimations() override; // 8063ade4
  void afterEntranceAnimations() override;  // 8063ae94
  void beforeExitAnimations() override;     // 8063aee0
  void afterExitAnimations() override;      // 8063af90
  void afterControlUpdate() override;       // 8063afc8
  void onResume() override;                 // 8063b124

  //! Sets up a race between random characters on a random course.
  void prepareDemo();                       // 8063b130

  ManipulatorManager mManipulatorManager; // 0x44
  CtrlMenuPressStart mPressStart;         // 0x54
  TitleImage mTitleImage;                 // 0x1c8
  bool mHasController;                    // 0x33c
  PageId mNextPageId;                     // 0x340
  u32 mShownSince;                        // 0x344, the value of mDuration
  bool mIsMirrorUnlocked;                 // 0x348
  s32 mPicture;                           // 0x34c, see TitlePicture
};
static_assert(sizeof(Title) == 0x350);

//! The blurry picture behind the main menu.
class BlurryTitle : public Page { // ID 0x58
public:
  static const PageId id = PAGE_BLURRY_TITLE;

  BlurryTitle();                            // 8063b514
  ~BlurryTitle() override;                  // 8063b560
  void onInit() override;                   // 8063b5d4
  void onActivate() override;               // 8063b698
  void beforeEntranceAnimations() override; // 8063b7f0
  NW4R_UT_RTTI_DECL(BlurryTitle);           // 8063c38c

  LayoutUIControl mPicture;               // 0x44
  ManipulatorManager mManipulatorManager; // 0x1b8
};
static_assert(sizeof(BlurryTitle) == 0x1c8);

} // namespace Pages

//! Shows the movie of the title screen.
class TitleMovieControl : public LayoutUIControl {
public:
  enum {
    ANIMATION_HIDDEN,
    ANIMATION_FADE_IN,
    ANIMATION_SHOWN,
    ANIMATION_FADE_OUT,
  };

  TitleMovieControl();                      // 8063b804
  ~TitleMovieControl() override;            // 8063b840
  void initSelf() override;                 // 8063b938
  void onUpdate() override;                 // 8063b970
  NW4R_UT_RTTI_DECL(TitleMovieControl);     // 8063c380
  const char* getTypeName() const override; // 8063b7f4

  void load();                              // 8063b898
  void fadeIn();                            // 8063b974
  void fadeOut();                           // 8063ba24
  bool isHidden() const;                    // 8063bad4
  s32 getAnimation() const { return mAnimator.getAnimationGroupById(0).mCurAnimation; }
};
static_assert(sizeof(TitleMovieControl) == 0x174);

namespace Pages {

//! Plays the movie of the title screen.
class TitleMovie : public Page { // ID 0x59
public:
  static const PageId id = PAGE_TITLE_MOVIE;

  TitleMovie();                             // 8063bb08
  ~TitleMovie() override;                   // 8063bb6c
  void onInit() override;                   // 8063bbe4
  void onActivate() override;               // 8063bcf8
  void onDeactivate() override;             // 8063be88
  void afterExitAnimations() override;      // 8063be44
  void beforeControlUpdate() override;      // 8063be9c
  void afterControlUpdate() override;       // 8063bfcc
  NW4R_UT_RTTI_DECL(TitleMovie);            // 8063c374

  TitleMovieControl mMovie;               // 0x44
  ManipulatorManager mManipulatorManager; // 0x1b8
  u32 mShownSince;                        // 0x1c8, the value of mDuration
  bool mHasController;                    // 0x1cc
};
static_assert(sizeof(TitleMovie) == 0x1d0);

//! The text that asks for a button press during a demo race.
class BlinkingPressA : public Page { // ID 0x5f
public:
  static const PageId id = PAGE_BLINKING_PRESS_A;

  BlinkingPressA();                         // 8063c0ac
  ~BlinkingPressA() override;               // 8063c110
  void onInit() override;                   // 8063c188
  void onActivate() override;               // 8063c210
  void onDeactivate() override;             // 8063c268
  void afterControlUpdate() override;       // 8063c27c
  NW4R_UT_RTTI_DECL(BlinkingPressA);        // 8063c368

  ManipulatorManager mManipulatorManager; // 0x44
  bool mHasController;                    // 0x54
  CtrlMenuPressStart mPressStart;         // 0x58
};
static_assert(sizeof(BlinkingPressA) == 0x1cc);

} // namespace Pages
} // namespace UI
