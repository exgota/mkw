#pragma once

// Class names and layouts adapted from Pulsar
// (GameSource/MarioKartWii/3D/Model/Menu/MenuModelMgr.hpp, MenuDriverModel.hpp and MenuKartModel.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <model/AnmDirector.hpp>
#include <model/ModelDirector.hpp>
#include <rk_types.h>
#include <system/RaceConfig.hpp>

class MiiHeadsModel;
class TextureHolder;
class ToadetteHair;

//! The model that turns behind the buttons of the menus.
class BackModelMgr {
public:
  enum { MODEL_COUNT = 4 };

  BackModelMgr();                    // 8082f408
  virtual ~BackModelMgr();           // 8082f4d4
  void init();                       // 8082f514
  void update();                     // 8082f5f8
  void setModel(s32 type, bool restart); // 8082f780
  void setVisible(bool isVisible);   // 8082f84c

  ModelDirector* mCurModel;          // 0x04
  ModelDirector** mModels;           // 0x08
  s32 mCurType;                      // 0x0c, a MenuModelBRRESHandle::BackModel
};
static_assert(sizeof(BackModelMgr) == 0x10);

//! A model shown in the menus.
class MenuModel {
public:
  virtual ~MenuModel() {}
  virtual void init() {}             // 80831c18
  virtual void update() {}           // 80831c14
  virtual void setVisible(bool isVisible) { // 80830a5c
    if (mModel->isLoaded()) {
      mModel->setVisible(isVisible);
    }
  }
  virtual void setTransparent(bool isTransparent) { // 8059f4f0
    if (mModel->isLoaded()) {
      mModel->setTransparent(isTransparent);
    }
  }

  void setScale(f32 scale) {
    if (mModel->isLoaded()) {
      mModel->setScale(scale);
    }
  }
  void setScale(const EGG::Vector3f& scale) {
    if (mModel->isLoaded()) {
      mModel->setScale(scale);
    }
  }
  void setMtx(const EGG::Matrix34f& mtx) {
    if (mModel->isLoaded()) {
      mModel->setMtx(mtx);
    }
  }

  ModelDirector* mModel; // 0x04
};

//! The model of a driver, standing alone or sitting on a vehicle.
class MenuDriverModel : public MenuModel {
public:
  enum State {
    STATE_IDLE,
    STATE_SELECTED,
    STATE_ON_KART,
    STATE_ON_KART_CHOSEN,
  };

  MenuDriverModel();                 // 8082f860
  ~MenuDriverModel() override {}     // 80830708
  void init() override;              // 8082f8f8
  void update() override;            // 8082ff0c
  //! Returns where the driver sits on the vehicle.
  EGG::Vector3f getSeatPosition();   // 8082fa90
  //! Plays the animations of the new state. `playerId` is -1 if no player looks at this model.
  void switchState(s32 playerId, State state); // 8082fb78
  //! Loads the animations for sitting on the vehicles of a player.
  void linkVehicleAnimations(s32 playerId); // 808300a0
  //! Returns the animation for sitting on a kart, a bike or a sport bike.
  u16 getVehicleAnimation(s32 vehicle); // 80830134

  State mState;                      // 0x08
  AnmDirector* mStandingAnimations;  // 0x0c
  AnmDirector* mVehicleAnimations;   // 0x10
  s32 mVehicle;                      // 0x14
  s32 mId;                           // 0x18
  EGG::Vector3f mPosition;           // 0x1c
};
static_assert(sizeof(MenuDriverModel) == 0x28);

//! The drivers of the menus, and which one each player looks at.
class MenuDriverModelMgr {
public:
  enum { MODEL_MII = 0x18, MII_MODEL_COUNT = 2 };

  struct Player {
    s32 mCharacterId;                // 0x00
    bool mIsVisible;                 // 0x04
    MenuDriverModel* mModel;         // 0x08
  };

  MenuDriverModelMgr(u8 playerCount); // 80830180
  virtual ~MenuDriverModelMgr() {}    // 80831bd4
  void init();                        // 80830748
  void update();                      // 808307b0
  //! Shows only the driver of one player.
  void showPlayer(s32 playerId);      // 80830a80
  void setPlayerVisible(s32 playerId, bool isVisible); // 80830c3c
  void linkVehicleAnimations(s32 playerId); // 80830c64
  void setPlayerCharacter(s32 playerId, s32 characterId); // 80830d00
  void unloadMiiBodies(u8 playerId);  // 8083104c
  void loadMiiBodies(u8 playerId, EGG::Heap* heap); // 80831100
  void changeMiiHead(u8 playerId, System::Mii* mii); // 8083144c
  void setMii(u8 playerId, System::Mii* mii); // 80831534
  //! Replaces the driver of the second player by the one of a ghost.
  void setGhostDriver(s32 characterId, System::Mii* mii); // 80831724
  //! Returns the character that stands for a Mii in outfit A.
  static s32 getMiiCharacter(const System::Mii* mii); // 80831af4
  //! Returns whether to show Miis even if the player turned them off.
  static bool isMiiForceShown();      // 80831b94

  MenuDriverModel* getPlayerModel(int playerId) { return mPlayers[playerId].mModel; }
  bool isPlayerVisible(int playerId) const { return mPlayers[playerId].mIsVisible; }
  //! Returns the model for the Mii of a player in outfit A (0) or B (1).
  static s32 getMiiModelIdx(s32 playerId, s32 outfit) { return playerId * MII_MODEL_COUNT + MODEL_MII + outfit; }
  MenuDriverModel* getModel(s32 modelIdx) { return &mModels[modelIdx]; }

  MenuDriverModel* mModels;          // 0x04, the characters, then two outfits for each player's Mii
  u8 mPlayerCount;                   // 0x08
  u8 mModelCount;                    // 0x09
  s32 mLongestAnimation;             // 0x0c, in frames
  Player mPlayers[4];                // 0x10
  u8 _40[0x44 - 0x40];
  System::Mii** mMiis;               // 0x44
  MiiHeadsModel** mMiiHeads;         // 0x48
  ToadetteHair* mBangs;              // 0x4c
  ToadetteHair* mGhostBangs;         // 0x50
};
static_assert(sizeof(MenuDriverModelMgr) == 0x54);

//! One vehicle of the menus, which a player can look at and which has its picture on a button.
class MenuKartModel : public MenuModel {
public:
  enum {
    FLAG_LOCKED = 1 << 0,
  };

  MenuKartModel();                   // 80831f60
  ~MenuKartModel() override;         // 80831f84
  void init() override;              // 80832240
  void update() override;            // 8083275c
  bool load(u8 playerId, s32 characterId, s32 vehicleId, EGG::Heap* heap, u16 pictureWidth,
            u16 pictureHeight);      // 80831fc4
  //! Returns the current rotation in radians.
  EGG::Vector3f getRotation() const;
  //! Returns where the driver sits on the scaled vehicle.
  EGG::Vector3f getSeatPosition(f32 scale) const;
  void setKartScale(f32 scale);
  void setDriverScale(f32 scale);

  s32 mVehicleId;                    // 0x08
  s32 mCharacterId;                  // 0x0c
  EGG::Allocator* mAllocator;        // 0x10
  MenuDriverModel* mDriver;          // 0x14
  MenuModel mPictureModel;           // 0x18
  TextureHolder* mPicture;           // 0x20
  u16 mFlags;                        // 0x24
  f32 mAngle;                        // 0x28, half degrees
};
static_assert(sizeof(MenuKartModel) == 0x2c);

//! How the picture of a vehicle is taken. The files IconParam_*.bin have one for each group of three vehicles.
struct KartPictureParam {
  KartPictureParam() {}              // 80832cbc
  ~KartPictureParam() {}             // 80832cc0

  f32 mScale;                        // 0x00
  EGG::Vector3f mRotation;           // 0x04, degrees
  EGG::Vector3f mPosition;           // 0x10
};
static_assert(sizeof(KartPictureParam) == 0x1c);

//! The vehicles of the menus, twelve for each player.
class MenuKartModelMgr {
public:
  struct Player {
    MenuKartModel* mModels;          // 0x00
    s32 mIndex;                      // 0x04
    bool mHasLoadRequest;            // 0x08
    bool mIsLoaded;                  // 0x09
    bool mIsVisible;                 // 0x0a
    bool _0b;                        // 0x0b
    System::BattleTeam mTeam;        // 0x0c
  };

  MenuKartModelMgr(u8 playerCount);  // 80832ae8
  virtual ~MenuKartModelMgr() {}     // 808334a0
  //! Loads the vehicles of all players whose files are there.
  void load();                       // 80832d00
  void reset();                      // 80832f98
  void update();                     // 8083300c
  //! Shows only the vehicle of one player.
  void showPlayer(s32 playerId);     // 808331c4
  void setPlayerVehicle(u8 playerId, s32 vehicleId); // 80833290
  void requestLoad(u8 playerId);     // 808332e8
  void setPlayerVisible(u8 playerId, bool isVisible); // 808333ac
  void setModelsVisible(u8 playerId, bool isVisible) {
    for (u8 i = 0; mPlayers[playerId].mIsLoaded && i < mModelCount; i++) {
      mPlayers[playerId].mModels[i].setVisible(isVisible);
    }
  }
  //! Returns the vehicle that a player looks at.
  MenuKartModel* getPlayerModel(u8 playerId); // 80833444
  MenuKartModel* getModel(u8 playerId, u32 modelIdx); // 80833474

  u8 mModelCount;                    // 0x04
  u8 mPlayerCount;                   // 0x05
  Player mPlayers[4];                // 0x08
  u16 mPictureWidth;                 // 0x48
  u16 mPictureHeight;                // 0x4a
  void (*mLoadCallback)(u8 playerId); // 0x4c
  u16 mFrame;                        // 0x50, all vehicles turn by it
  KartPictureParam* mPictureParams;  // 0x54
};
static_assert(sizeof(MenuKartModelMgr) == 0x58);

//! Owns the models that the menus draw into textures.
class MenuModelMgr {
public:
  static MenuModelMgr* sInstance;    // 809c1988

  //! Returns the picture of a vehicle, or null if it is not drawn yet.
  TextureHolder* getKartTexture(u8 playerId, u32 modelIdx); // 8059e644

  static MenuModelMgr* getInstance() { return sInstance; }
  MenuKartModelMgr* getKartModels() { return mKartModels; }
  EGG::Heap* getPictureHeap() { return mPictureHeap; }

  u8 _00[0x14];                      // the disposer and the virtual table
  MenuDriverModelMgr* mDriverModels; // 0x14
  MenuKartModelMgr* mKartModels;     // 0x18
  BackModelMgr* mBackModels;         // 0x1c
  bool mIsActive;                    // 0x20
  u8 mPlayerCount;                   // 0x21
  u8 _22[0x2c - 0x22];
  EGG::ExpHeap* mMiiHeaps[4];        // 0x2c, for the Mii of each player
  EGG::ExpHeap* mPictureHeap;        // 0x3c
};
