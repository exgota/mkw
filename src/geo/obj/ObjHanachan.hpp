// The Wigglers of Maple Treeway and of the tournament boss fight: the head, the body segments and the object that
// moves them.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHanachan.cc
// Class layouts from Pulsar (MIT, Copyright (c) 2023 MelgMKW): GameSource/MarioKartWii/Objects/Collidable/Hanachan.hpp
#pragma once

#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "model/ModelCalc.hpp"

#include <nw4r/g3d/g3d_calcworld.hpp>
#include <nw4r/ut/utColor.hpp>

extern "C" const EGG::Vector3f lbl_802A4148; // ez

namespace Field {
struct ColInfo;
struct ColInfoPartial;
}

/// Simulated chain that the segments follow.
class HanachanChain {
public:
  HanachanChain(u8 count, const f32* lengths);
  ~HanachanChain();

  u8 _00[0x50];
};

/// One segment: the head or a piece of the body.
class HanachanPart : public ObjectCollidable {
public:
  enum { JUMP_FRAME_NONE = -1, COLOR_FRAME_NONE = -1 };

  HanachanPart(const char* name, const char* debugName)
      : ObjectCollidable(name, lbl_802A4100, lbl_802A4148, lbl_802A4148, (u32)debugName), mIsHit(false),
        mHitFrame(1000), mHitOffset(lbl_802A4100) {}
  HanachanPart(const System::MapdataGeoObj& gobj, const char* debugName)
      : ObjectCollidable(gobj, debugName), mIsHit(false), mHitFrame(1000), mHitOffset(lbl_802A4100) {}
  ~HanachanPart() override {}

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getSubFileName() const override { return "hanachan"; }
  void loadModels() override;
  void loadRoute() override {}
  void updateModelMatrix() override {
    Object::updateModelMatrix();
    applyHitOffset();
  }
  bool vf84() override { return true; }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  virtual void becomeAngry() = 0;                                       // 0xec
  virtual void becomeCalm() = 0;                                        // 0xf0
  virtual void setColor(const nw4r::ut::Color& color) = 0;              // 0xf4
  virtual bool isHead() = 0;                                            // 0xf8
  virtual ModelDirector* getVisibleModel() = 0;                         // 0xfc
  virtual void setHitsBoostingKarts(bool hits);                         // 0x100
  virtual void setHitsAllKarts(bool hits) { mHitsAllKarts = hits; }     // 0x104

  void calcHitOffset();
  void applyHitOffset();
  void startJump();
  void calcJump();
  bool isLanding(const EGG::Vector3f& offset, Field::ColInfo* colInfo);
  bool isLandingAgain(const EGG::Vector3f& offset);
  bool isLandingAgain(const EGG::Vector3f& offset, Field::ColInfoPartial* colInfo);
  void startSmoke();
  void startFlash();
  void calcFlash() NEVER_INLINE;
  void startFade();
  void calcFade() NEVER_INLINE;
  void setModelColor(const nw4r::ut::Color& color, ModelDirector* model);

  bool mIsHit;              // 0xb0, a kart touched it in this frame
  u32 mHitFrame;            // 0xb4, time since a kart touched it
  EGG::Vector3f mHitOffset; // 0xb8
  s32 mJumpFrame;           // 0xc4
  u32 mLandFrame;           // 0xc8, jump frame of the first landing
  f32 mGroundY;             // 0xcc
  bool mHasLanded;          // 0xd0, still jumps a second time
  bool mHasFinishedJump;    // 0xd1
  bool mIsIntangible;       // 0xd2
  nw4r::ut::Color mColor;   // 0xd4
  s16 mFlashFrame;          // 0xd8, from black to red
  bool mHasFinishedFlash;   // 0xda
  s16 mFadeFrame;           // 0xdc, back to black
  bool mHasFinishedFade;    // 0xde
  bool mHasFaded;           // 0xdf
  bool mHitsBoostingKarts;  // 0xe0
  bool mHitsAllKarts;       // 0xe1
};
static_assert(sizeof(HanachanPart) == 0xe4);

#pragma legacy_struct_alignment on
class HanachanHead : public HanachanPart {
public:
  /// Places the effects while the scene works out the position of the head.
  class CalcWorldCallback : public ModelCalcBase, public nw4r::g3d::ICalcWorldCallback {
  public:
    CalcWorldCallback(ModelDirector* model, ModelDirector* other, u32 nodeId, HanachanHead* head);

    HanachanHead* mHead; // 0x0c

    void ExecCallbackB(nw4r::g3d::WorldMtxManip* manip, nw4r::g3d::ResMdl model,
                       nw4r::g3d::FuncObjCalcWorld* function) override;
  };

  explicit HanachanHead(const char* name);

  void onStart() override;
  void update() override;
  const char* getBrresName() const override { return "hanachan"; }
  void loadAnimations() override {
    const char* names[3] = {"head_walk", "head_wait", "head_wait2"};
    AnmType types[3] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    const u8 blends[3] = {true, true, true};
    linkAnimations(names, types, 3, blends);
  }
  void loadCollision() override;
  virtual int getAnimationCount() { return 3; } // 0x108
  void updateShadow() override { mShadowModel->setMtx(getTransform()); }
  void updateCollision() override;

  void becomeAngry() override {
    mModel->setVisible(false);
    mAngryModel->setVisible(true);
    mAngryModel->getAnmDirector()->play(3, 0.0f, 1.0f);
    mIsAngry = true;
  }
  void becomeCalm() override {
    mModel->setVisible(true);
    mAngryModel->setVisible(false);
    mIsAngry = false;
  }
  void setColor(const nw4r::ut::Color& color) override {
    setModelColor(color, mModel);
    setModelColor(color, mAngryModel);
  }
  bool isHead() override { return true; }
  ModelDirector* getVisibleModel() override {
    if (mIsAngry) {
      return mAngryModel;
    }
    return mModel;
  }
  ~HanachanHead() override {}

  void loadAngryModel();
  void calcBlowEffect(const EGG::Matrix34f& mtx);
  void calcAngryEffect(const EGG::Matrix34f& mtx);
  void playHitSound();
  void playJumpSound();

  /// Fades to an animation on both models.
  void playAnimation(u16 idx) {
    mModel->getAnmDirector()->playBlend(idx, true, 0.0f, 1.0f);
    mAngryModel->getAnmDirector()->playBlend(idx, true, 0.0f, 1.0f);
  }
  void setAnimationRate(f32 rate) {
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
    mAngryModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
  }

  ModelDirector* mAngryModel;       // 0xe4
  EGG::Effect* mBlowEffect;         // 0xe8
  EGG::Effect* mAngryEffect;        // 0xec
  CalcWorldCallback* mCalcCallback; // 0xf0
  EGG::Vector3f mLastPosition;      // 0xf4
  bool mIsAngry;                    // 0x100
};
static_assert(sizeof(HanachanHead) == 0x104);

#pragma legacy_struct_alignment off

class HanachanBody : public HanachanPart {
public:

  void onStart() override;
  const char* getSubFileName() const override { return mModelName; }
  const char* getShadowModelName() const override { return "hanachan-body_shadow"; }
  void loadAnimations() override;
  void updateCollision() override;
  virtual int getAnimationCount() { return 3; } // 0x108

  void becomeAngry() override { mModel->getAnmDirector()->play(2, 0.0f, 1.0f); }
  void becomeCalm() override { mModel->getAnmDirector()->play(2, 0.0f, 0.0f); }
  void setColor(const nw4r::ut::Color& color) override { setModelColor(color, mModel); }
  bool isHead() override { return false; }
  ModelDirector* getVisibleModel() override { return mModel; }
  ~HanachanBody() override {}

  void playAnimation(u16 idx) { mModel->getAnmDirector()->playBlend(idx, true, 0.0f, 1.0f); }
  void setAnimationRate(f32 rate) { mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate); }

  HanachanBody(const System::MapdataGeoObj& gobj, const char* modelName)
      : HanachanPart(gobj, "\x93\xb7\x91\xcc"), mModelName(modelName) {}

  const char* mModelName;      // 0xe4
  u32 _e8;                     // 0xe8
  bool mIsLast;                // 0xec
  EGG::Vector3f mLastPosition; // 0xf0
};
static_assert(sizeof(HanachanBody) == 0xfc);

/// The whole Wiggler.
class ObjHanachan : public ObjectCollidable, public StatePtmfTrigger<ObjHanachan> {
public:
  enum State { STATE_WALK, STATE_WAIT };

  /// Does the route bend at the head?
  enum Turn { TURN_NONE = -1, TURN_UNKNOWN = 0, TURN_LEFT = 1, TURN_RIGHT = 2 };

  explicit ObjHanachan(const System::MapdataGeoObj& gobj);
  ~ObjHanachan() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}
  void updateModel() override {}

  virtual void onRailPoint();                                                          // 0xf8
  virtual bool shouldStartMoving();                                                    // 0xfc
  virtual void startMoving();                                                          // 0x100
  virtual bool hitsItems();                                                            // 0x104
  virtual void updateChainHead();                                                      // 0x108
  virtual void calcWalkAnimation();                                                    // 0x10c
  virtual void setPartTransform(HanachanPart* part, const EGG::Vector3f& position, const EGG::Vector3f& up,
                                const EGG::Vector3f& forward, int idx);                 // 0x110
  virtual bool followsRoute();                                                         // 0x114
  virtual u16 getWaitAnimationFrame();                                                 // 0x118

  void enterWalk();
  void calcWalk();
  void enterWait();
  void calcWait();
  void exitWait();
  void calcStates();

  void calcRail();
  void calcParts();
  static EGG::Vector3f interpolate(f32 t, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;
  void initRail();
  void initParts() NEVER_INLINE;
  void initAnimations();
  void initChain();
  void setChainParameters(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 gravity);
  void calcTurnMotion();
  void calcDefaultMotion();
  void calcLeftTurnMotion(u32 frame);
  void calcRightTurnMotion(u32 frame);
  void calcSideMotion(f32 amplitude, u16 frame, f32 period, f32 waveLength);
  void calcStop();
  int calcTurn() NEVER_INLINE;
  void startWalkAnimations();
  void startWaitAnimations();
  void calcWaitAnimations();
  void calcWaitMotion();
  void calcSway();
  void saveTurnFrame();
  void calcHits();
  void calcLight();
  void calcPartHits();
  void calcWave();
  void setSpeed(f32 speed);
  void startFlash();
  void startFade();
  void becomeAngry();
  void becomeCalm();
  void startJump();
  void startJumpAnimations();
  void calcJumpAnimations();
  void startColorChange();
  bool calcBecomeAngry();
  bool calcBecomeCalm();
  void hitItems() NEVER_INLINE;

  bool isInFrame(u32 frame) const { return frame == mStateFrames; }
  static f32 getScale() { return sScale; }

  u8 mPartCount;                    // 0xd0
  s32 mBodyCount;                   // 0xd4
  HanachanHead* mHead;              // 0xd8
  HanachanBody** mBodies;           // 0xdc
  HanachanPart** mParts;            // 0xe0, the head and the body
  HanachanChain* mChain;            // 0xe4
  HanachanChain* mSpareChain;       // 0xe8
  f32 mWalkSpeed;                   // 0xec
  f32* mLinkLengths;                // 0xf0
  f32* mDistances;                  // 0xf4, from the head
  f32 mTurnWaveLength;              // 0xf8
  EGG::Vector3f* mLastPositions;    // 0xfc, of the body
  f32* mMovedDistances;             // 0x100, of the body in the last frame
  u8 mWaitAnimationFrames;          // 0x104
  f32 mSpeed;                       // 0x108
  u16 mWaitFrames;                  // 0x10c
  f32 mSwayAmplitude;               // 0x110
  u16 _114;                         // 0x114
  bool mShouldWait;                 // 0x116
  u16 mLeftTurnFrame;               // 0x118
  u16 mRightTurnFrame;              // 0x11a
  u16 mSavedLeftTurnFrames;         // 0x11c
  u16 mSavedRightTurnFrames;        // 0x11e
  EGG::Vector3f mLastRailDirection; // 0x120
  s32 mTurn;                        // 0x12c
  s32 mLastTurn;                    // 0x130
  s32 mWaveFrame;                   // 0x134
  u8 mWaveStart;                    // 0x138
  u8 mWaveEnd;                      // 0x139
  bool mIsFading;                   // 0x13a

  static f32 sScale;
  static StatePtmfTrigger<ObjHanachan>::Entry sStates[2];
};
static_assert(sizeof(ObjHanachan) == 0x13c);
