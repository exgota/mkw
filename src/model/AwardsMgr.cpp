// The stand and the players of the award ceremony.
// Class layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include "model/AwardsMgr.hpp"

#include "model/AnmDirector.hpp"
#include "model/MiiHeadsModel.hpp"
#include "model/ShadowModelDirector.hpp"
#include "net/FixedPoolList.hpp"
#include "system/Mii.hpp"
#include "system/RaceManager.hpp"
#include "system/ResourceManager.hpp"
#include "system/WeightClass.hpp"
#include "ui/section/SectionMgr.hpp"
#include "util/Random.hpp"

extern "C" {
const char* lim_sprintf(const char* format, ...);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 scale);
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 scale);
void MiiHeadsModel_setExpression(MiiHeadsModel* model, s32 expression);
void fn_1_2CEAD8(EGG::Matrix34f& mtx, f32 angle); // turns the matrix around its up axis
void VWarning(const char* file, int line, const char* format, ...);
f32 FrSqrt(f32 x);
extern const char lbl_1_data_2B24[];     // "arithmetic.h"
extern const char lbl_1_data_2B00[];     // "FSqrt: Input is out of the domain."
extern const EGG::Vector3f lbl_802A4148; // ez
}

static inline f32 square(f32 x) { return x * x; }

// nw4r's square root, with the check of its debug version
static inline f32 checkedSqrt(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

enum { SOUND_ARCHIVE_NONE = 9 };

AwardsMgr* AwardsMgr::sInstance;

static EGG::Vector3f sStandPosition(0.0f, 1224.0f, 27850.0f);
static EGG::Vector3f sOffset(0.0f, 0.0f, 0.0f);

template <>
EGG::TDisposer<AwardsMgr>::~TDisposer() {
  AwardsMgr::destroyInstance();
}

AwardsMgr* AwardsMgr::createInstance() {
  if (sInstance == nullptr) {
    sInstance = new AwardsMgr();
  }
  return sInstance;
}

void AwardsMgr::destroyInstance() {
  if (sInstance != nullptr) {
    AwardsMgr* instance = sInstance;
    sInstance = nullptr;
    delete instance;
  }
}

// The constants of this file start with 0.0f. This function keeps it there.
static inline void useFirstConstant() { f32 zero = 0.0f; }

AwardsMgr::AwardsMgr() {
  useFirstConstant();
  for (s32 i = 0; i < CHARACTER_COUNT; i++) {
    mVariants[i] = 0;
  }
}

AwardsMgr::~AwardsMgr() {}

// By weight class
static const f32 sRadii[] = {60.0f, 80.0f, 100.0f};
static const f32 sShadowScales[] = {0.4f, 0.5f, 0.75f};
static const f32 sPairOffsets[] = {120.0f, 135.0f, 150.0f};
static const f32 sTeamOf3Offsets[] = {190.0f, 205.0f, 220.0f};
static const f32 sSideOffsets[] = {170.0f, 210.0f, 180.0f};
static const f32 sFrontOffsets[] = {140.0f, 185.0f, 170.0f};
// By AwardsMgr::Mode
static const f32 sLoserOffsets[] = {200.0f, 250.0f, 250.0f, 380.0f};
// By weight class
static const f32 sLoserDepths[] = {100.0f, 100.0f, 250.0f};

static inline void setScale(ModelDirector*& model, f32 scale) {
  EGG::Matrix34f mtx;
  mtx.makeS(EGG::Vector3f(scale, scale, scale));
  model->setMtx(mtx);
}

static inline void loadStandModel(ModelDirector*& stand, nw4r::g3d::ResFile& file, const char* fileName,
                                  const char* modelName) {
  stand = new ModelDirector(6, 0);
  ModelDirector::bindResFile(file, 7, fileName);
  stand->load(modelName, file, nullptr);
  setScale(stand, 1.0f);
  stand->setVisible(false);
}

static inline System::RaceConfig::Scenario* getAwardsScenario() {
  return &System::RaceConfig::spInstance->mAwardsScenario;
}

void AwardsMgr::init() {
  System::RaceConfig::Scenario* scenario = getAwardsScenario();
  loadStand();

  s32 slots[PLAYER_COUNT];
  loadPlayers(scenario, slots);

  s32 winners[PLAYER_COUNT] = {0, 1, 2};
  winners[3] = SLOT_NONE;
  winners[4] = SLOT_NONE;
  winners[5] = SLOT_NONE;
  winners[6] = SLOT_NONE;
  winners[7] = SLOT_NONE;
  winners[8] = SLOT_NONE;
  winners[9] = SLOT_NONE;
  winners[10] = SLOT_NONE;
  winners[11] = SLOT_NONE;
  s32 losers[PLAYER_COUNT] = {3, 4, 5, 6, 7, 8, 9, 10, 11};
  losers[9] = SLOT_NONE;
  losers[10] = SLOT_NONE;
  losers[11] = SLOT_NONE;
  s32 winnerPositions[PLAYER_COUNT];
  s32 loserPositions[PLAYER_COUNT];
  bool isWinnerHuman[PLAYER_COUNT];
  s32 playerCount = 0;
  s32 humanCount = 0;
  s32 winnerCount = 0;
  s32 loserCount = 0;
  bool isTeam = (scenario->mSettings.mModeFlags & System::RaceConfig::Settings::MODE_FLAG_TEAMS) != 0;

  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    System::RaceConfig::Player& player = scenario->playerAt(i);
    bool isHuman;
    if (player.mPlayerType == System::RaceConfig::Player::TYPE_REAL_LOCAL ||
        player.mPlayerType == System::RaceConfig::Player::TYPE_UNUSED) {
      isHuman = true;
      playerCount++;
      humanCount++;
    } else if (player.mPlayerType == System::RaceConfig::Player::TYPE_CPU) {
      isHuman = false;
      playerCount++;
    } else {
      continue;
    }

    if (player.mVehicleId >= System::STANDARD_BIKE_S) {
      setVariant(slots[i]);
    }

    bool isWinner;
    if (isTeam) {
      isWinner = UI::SectionMgr::sInstance->mSectionParams->mLastBattleWinningTeam == player.mTeam;
    } else {
      isWinner = player._e0 <= 3;
    }

    if (isWinner) {
      if (isTeam) {
        // Humans first, then by position
        s32 pos;
        for (pos = 0; pos < winnerCount; pos++) {
          if (isHuman) {
            if (!isWinnerHuman[pos] || player._e0 < winnerPositions[pos]) {
              break;
            }
          } else {
            if (!isWinnerHuman[pos] && player._e0 < winnerPositions[pos]) {
              break;
            }
          }
        }
        for (s32 j = winnerCount; j > pos; j--) {
          winners[j] = winners[j - 1];
          winnerPositions[j] = winnerPositions[j - 1];
          isWinnerHuman[j] = isWinnerHuman[j - 1];
        }
        winners[pos] = slots[i];
        winnerPositions[pos] = player._e0;
        isWinnerHuman[pos] = isHuman;
      } else {
        s32 pos;
        for (pos = 0; pos < winnerCount; pos++) {
          if (player._e0 < winnerPositions[pos]) {
            break;
          }
        }
        for (s32 j = winnerCount; j > pos; j--) {
          winners[j] = winners[j - 1];
          winnerPositions[j] = winnerPositions[j - 1];
        }
        winners[pos] = slots[i];
        winnerPositions[pos] = player._e0;
      }
      winnerCount++;
    } else {
      s32 pos;
      for (pos = 0; pos < loserCount; pos++) {
        if (player._e0 < loserPositions[pos]) {
          break;
        }
      }
      for (s32 j = loserCount; j > pos; j--) {
        losers[j] = losers[j - 1];
        loserPositions[j] = loserPositions[j - 1];
      }
      losers[pos] = slots[i];
      loserPositions[pos] = player._e0;
      loserCount++;
    }
  }

  for (s32 i = winnerCount; i < PLAYER_COUNT; i++) {
    winners[i] = SLOT_NONE;
  }
  for (s32 i = loserCount; i < PLAYER_COUNT; i++) {
    losers[i] = SLOT_NONE;
  }

  setParams(isTeam, playerCount, humanCount, winnerCount);
  setPlayers(winners, losers);
}

void AwardsMgr::loadStand() {
  loadStandModel(mStands[0], mStandFiles[0], "v_stand1.brres", "v_stand1");
  loadStandModel(mStands[1], mStandFiles[1], "v_stand1.brres", "v_stand4");
  loadStandModel(mStands[2], mStandFiles[2], "v_stand1.brres", "v_stand3");
  loadStandModel(mStands[3], mStandFiles[3], "v_stand1.brres", "v_stand2");
}

static inline void linkChr(ModelDirector* model, u16 idx, nw4r::g3d::ResFile file, const char* name) {
  if (file.GetResAnmChr(name).IsValid()) {
    model->linkAnimation(idx, file, name, ANM_TYPE_CHR, false, nullptr, SOUND_ARCHIVE_NONE);
  } else {
    model->linkEmptyAnimation(idx);
  }
}

static inline void linkTexPat(ModelDirector* model, u16 idx, nw4r::g3d::ResFile file, const char* name) {
  if (file.GetResAnmTexPat(name).IsValid()) {
    model->linkAnimation(idx, file, name, ANM_TYPE_TEX_PAT, false, nullptr, SOUND_ARCHIVE_NONE);
  } else {
    model->linkEmptyAnimation(idx);
  }
}

static inline void linkTexSrt(ModelDirector* model, u16 idx, nw4r::g3d::ResFile file, const char* name) {
  if (file.GetResAnmTexSrt(name).IsValid()) {
    model->linkAnimation(idx, file, name, ANM_TYPE_TEX_SRT, false, nullptr, SOUND_ARCHIVE_NONE);
  } else {
    model->linkEmptyAnimation(idx);
  }
}

void AwardsMgr::loadPlayers(System::RaceConfig::Scenario* scenario, s32* slots) {
  bool isUsed[CHARACTER_COUNT];
  s32 characters[CHARACTER_COUNT];
  System::Mii* miis[CHARACTER_COUNT];
  for (s32 i = 0; i < CHARACTER_COUNT; i++) {
    isUsed[i] = false;
    characters[i] = SLOT_NONE;
    miis[i] = nullptr;
  }
  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    slots[i] = PLAYER_COUNT;
  }

  // Each character has its own slot. Further players of the same one get a free slot.
  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    System::RaceConfig::Player& player = scenario->playerAt(i);
    if (player.mPlayerType != System::RaceConfig::Player::TYPE_NONE) {
      s32 character = player.mCharacterId;
      if (isUsed[character]) {
        slots[i] = -1;
      } else {
        slots[i] = character;
        isUsed[character] = true;
        miis[character] = character < System::MII_S_A_MALE ? nullptr : &player.mMii;
        characters[character] = character;
      }
    }
  }
  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    if (slots[i] == -1) {
      System::RaceConfig::Player& player = scenario->playerAt(i);
      s32 character = player.mCharacterId;
      for (s32 slot = 0; slot < CHARACTER_COUNT; slot++) {
        if (!isUsed[slot]) {
          slots[i] = slot;
          isUsed[slot] = true;
          miis[slot] = nullptr;  // Guess: only the register order suggests this store.
          miis[slot] = &player.mMii;
          characters[slot] = character;
          break;
        }
      }
    }
  }

  for (s32 i = 0; i < CHARACTER_COUNT; i++) {
    if (!isUsed[i]) {
      for (s32 variant = 0; variant < VARIANT_COUNT; variant++) {
        mShadows[i][variant] = nullptr;
        mModels[i][variant] = nullptr;
        mMiiHeads[i][variant] = nullptr;
      }
      continue;
    }

    System::Mii* mii = miis[i];
    bool isMii = mii != nullptr && mii->mIsLoaded;
    for (s32 variant = 0; variant < VARIANT_COUNT; variant++) {
      ModelDirector*& model = mModels[i][variant];
      const char* format;
      if (variant == 1) {
        format = "%s3.brres";
      } else {
        format = "%s.brres";
      }
      const char* fileName = lim_sprintf(format, System::getCharacterName((System::CharacterId)characters[i]));
      mHasFile[i][variant] = ModelDirector::resFileExists(7, fileName);
      if (!mHasFile[i][variant]) {
        if (variant == 1 || isMii) {
          mShadows[i][variant] = nullptr;
          mModels[i][variant] = nullptr;
          mMiiHeads[i][variant] = nullptr;
          continue;
        }
        switch (getCharacterWeightClass(characters[i])) {
        case WEIGHT_CLASS_LIGHT:
          fileName = "ko.brres";
          break;
        case WEIGHT_CLASS_MEDIUM:
          fileName = "mr.brres";
          break;
        case WEIGHT_CLASS_HEAVY:
          fileName = "kp.brres";
          break;
        }
      }

      nw4r::g3d::ResFile file;
      const char* modelName = "model";
      model = new ModelDirector(10, 0);
      ModelDirector::bindResFile(file, 7, fileName);
      if (isMii) {
        model->loadWithOption(modelName, file, 0x100, nullptr);
      } else {
        model->load(modelName, file, nullptr);
      }
      setScale(model, 1.0f);
      model->setVisible(false);

      linkChr(model, 0, file, "demowin");
      linkTexPat(model, 1, file, "demowin");
      linkTexSrt(model, 2, file, "demowin");
      linkChr(model, 3, file, "demooth");
      linkTexPat(model, 4, file, "demooth");
      linkTexSrt(model, 5, file, "demooth");

      if (isMii) {
        MiiHeadsModel* heads = new MiiHeadsModel(5, model, characters[i] - System::MII_S_A_MALE, mii, 0);
        mMiiHeads[i][variant] = heads;
        heads->setVisible(false);
        MiiHeadsModel_setExpression(mMiiHeads[i][variant], 2);
      } else {
        mMiiHeads[i][variant] = nullptr;
      }

      mShadows[i][variant] = new ShadowModelDirector(0);
      ShadowModelDirector* shadow = mShadows[i][variant];
      nw4r::g3d::ResFile shadowFile;
      ModelDirector::bindResFile(shadowFile, 7, "shadow.brres");
      shadow->loadMat1Shp1("shadow", shadowFile, nullptr);
      ShadowModelManager::spInstance->insertModel(shadow);
      EGG::Matrix34f mtx;
      mtx.makeS(EGG::Vector3f(1.0f, 1.0f, 1.0f));
      shadow->setMtx(mtx);
      shadow->setVisible(false);
    }
  }
}

static inline void stopAnimations(ModelDirector* model) {
  model->getAnmDirector()->stop(ANM_TYPE_CHR);
  model->getAnmDirector()->stop(ANM_TYPE_TEX_PAT);
  model->getAnmDirector()->stop(ANM_TYPE_TEX_SRT);
}

void AwardsMgr::startAnimations() {
  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    s32 winner = mWinners[i];
    s32 loser = mLosers[i];
    if (winner != SLOT_NONE) {
      ModelDirector* model = mModels[winner][mVariants[winner]];
      stopAnimations(model);
      if (model->isShown()) {
        playAnimation(model, getWinnerAnimation());
      }
    }
    if (loser != SLOT_NONE) {
      ModelDirector* model = mModels[loser][mVariants[loser]];
      stopAnimations(model);
      if (model->isShown()) {
        playAnimation(model, 3);
      }
    }
  }
}

void AwardsMgr::playAnimation(ModelDirector* model, u32 idx) {
  if (model->getAnmDirector()->getAnm(idx)->mType == ANM_TYPE_NONE) {
    return;
  }
  nw4r::g3d::AnmObjChrRes* anm = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::AnmObjChrRes>(
      model->getAnmDirector()->getAnm(idx)->mAnmObj);
  s32 frameCount = anm->GetResAnm().GetNumFrame();
  f32 frame = (s32)System::RaceManager::spInstance->random2->nextF32(frameCount);
  if (model->getAnmDirector()->getAnm(idx)->mType != ANM_TYPE_NONE) {
    model->getAnmDirector()->play(idx, frame, 1.0f);
  }
  if (model->getAnmDirector()->getAnm(idx + 1)->mType != ANM_TYPE_NONE) {
    model->getAnmDirector()->play(idx + 1, frame, 1.0f);
  }
  if (model->getAnmDirector()->getAnm(idx + 2)->mType != ANM_TYPE_NONE) {
    model->getAnmDirector()->play(idx + 2, frame, 1.0f);
  }
}

void AwardsMgr::calc() {}

void AwardsMgr::setParams(bool isTeam, s32 playerCount, s32 humanCount, s32 winnerCount) {
  if (isTeam) {
    if (winnerCount >= 4) {
      mMode = MODE_TEAM_LARGE;
    } else if (winnerCount == 3) {
      mMode = MODE_TEAM_3;
    } else {
      mMode = MODE_TEAM_SMALL;
    }
  } else {
    mMode = MODE_SOLO;
  }
  for (s32 i = 0; i < STAND_COUNT; i++) {
    mStands[i]->setVisible(i == mMode);
  }
  mPlayerCount = playerCount;
  mHumanCount = humanCount;
  mWinnerCount = winnerCount;
}

// Princesses wear another suit on a bike.
void AwardsMgr::setVariant(s32 slot) {
  switch (slot) {
  case System::DAISY:
  case System::PEACH:
  case System::ROSALINA:
    mVariants[slot] = 1;
    break;
  }
}

struct LoserNode {
  s32 mSlot;
  nw4r::ut::Node mNode;
};

// The heaviest first, free places last
struct LoserCmp {
  s32 operator()(const LoserNode* a, const LoserNode* b) const {
    if (a->mSlot == AwardsMgr::SLOT_NONE) {
      return 1;
    }
    if (b->mSlot == AwardsMgr::SLOT_NONE) {
      return -1;
    }
    s32 weightA = getCharacterWeightClass(a->mSlot);
    s32 weightB = getCharacterWeightClass(b->mSlot);
    if (weightA == weightB) {
      return 0;
    }
    return weightA < weightB ? 1 : -1;
  }
};

void AwardsMgr::setPlayers(const s32* winners, const s32* losers) {
  for (s32 i = 0; i < CHARACTER_COUNT; i++) {
    for (s32 variant = 0; variant < VARIANT_COUNT; variant++) {
      if (mModels[i][variant] != nullptr) {
        mModels[i][variant]->setVisible(false);
      }
      if (mShadows[i][variant] != nullptr) {
        mShadows[i][variant]->setVisible(false);
      }
      if (mMiiHeads[i][variant] != nullptr) {
        mMiiHeads[i][variant]->setVisible(false);
      }
    }
  }

  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    s32 winner = winners[i];
    mWinners[i] = winner;
    if (winner != SLOT_NONE) {
      if (mModels[winner][mVariants[winner]] != nullptr) {
        mModels[winner][mVariants[winner]]->setVisible(true);
      }
      if (mShadows[winner][mVariants[winner]] != nullptr) {
        mShadows[winner][mVariants[winner]]->setVisible(true);
      }
      if (mMiiHeads[winner][mVariants[winner]] != nullptr) {
        mMiiHeads[winner][mVariants[winner]]->setVisible(true);
      }
    }

    s32 loser = losers[i];
    mLosers[i] = loser;
    if (loser != SLOT_NONE) {
      if (mModels[loser][mVariants[loser]] != nullptr) {
        mModels[loser][mVariants[loser]]->setVisible(true);
      }
      if (mShadows[loser][mVariants[loser]] != nullptr) {
        mShadows[loser][mVariants[loser]]->setVisible(true);
      }
      if (mMiiHeads[loser][mVariants[loser]] != nullptr) {
        mMiiHeads[loser][mVariants[loser]]->setVisible(true);
      }
    }
  }

  Net::FixedPoolList<LoserNode, PLAYER_COUNT> list(offsetof(LoserNode, mNode));
  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    LoserNode* node = list.alloc();
    node->mSlot = mLosers[i];
    list.append(node);
    mLosersByPosition[i] = mLosers[i];
  }
  list.sort(LoserCmp());
  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    mLosers[i] = list.getNth(i)->mSlot;
  }

  place(true);
}

void AwardsMgr::place(bool startsAnimations) {
  // The stands of the teams are larger. The shift keeps them at the same place.
  const f32 scale = 1.25f;
  const f32 shift = 0.25f;
  const f32 depth = 100.0f;
  for (s32 i = 0; i < STAND_COUNT; i++) {
    EGG::Matrix34f mtx;
    if (i != 0) {
      mtx.makeS(EGG::Vector3f(scale, scale, scale));
      mtx.setBase(3, VEC3_sub(sOffset, Vec3_scale(Vec3_add(sStandPosition, Vec3_fromScale(lbl_802A4148, depth)), shift)));
    } else {
      mtx.makeT(sOffset);
    }
    mStands[i]->setMtx(mtx);
  }

  switch (mMode) {
  case MODE_SOLO:
    placeSoloWinners();
    break;
  case MODE_TEAM_SMALL:
    placeSmallTeam();
    break;
  case MODE_TEAM_3:
    placeTeamOf3();
    break;
  case MODE_TEAM_LARGE:
    placeLargeTeam();
    break;
  }
  placeLosers();
  if (startsAnimations) {
    startAnimations();
  }
}

void AwardsMgr::placeSoloWinners() {
  for (s32 i = 0; i < 3; i++) {
    s32 slot = mWinners[i];
    if (slot == SLOT_NONE) {
      break;
    }
    EGG::Vector3f position = Vec3_add(sStandPosition, sOffset);
    switch (i + 1) {
    case 1:
      position.y += 140.0f;
      break;
    case 2:
      position.y += 70.0f;
      position.x -= 225.0f;
      break;
    case 3:
      position.y += 70.0f;
      position.x += 225.0f;
      break;
    }

    EGG::Matrix34f mtx;
    mtx.makeT(position);
    mModels[slot][mVariants[slot]]->setMtx(mtx);
    f32 scale = sShadowScales[getCharacterWeightClass(slot)];
    mtx.makeST(EGG::Vector3f(scale, scale, scale), position);
    mShadows[slot][mVariants[slot]]->setMtx(mtx);
  }
}

void AwardsMgr::placeSmallTeam() {
  for (s32 i = 0; i < 2; i++) {
    s32 slot = mWinners[i];
    if (slot == SLOT_NONE) {
      break;
    }
    EGG::Vector3f position = Vec3_add(sStandPosition, sOffset);
    s32 weightClass = getCharacterWeightClass(slot);
    if (mWinnerCount == 2) {
      switch (i + 1) {
      case 1:
        position.x += sPairOffsets[weightClass];
        break;
      case 2:
        position.x -= sPairOffsets[weightClass];
        break;
      }
    }
    position.y += 100.0f;
    position.z += -100.0f;

    EGG::Matrix34f mtx;
    mtx.makeT(position);
    mModels[slot][mVariants[slot]]->setMtx(mtx);
    f32 scale = sShadowScales[getCharacterWeightClass(slot)];
    mtx.makeST(EGG::Vector3f(scale, scale, scale), position);
    mShadows[slot][mVariants[slot]]->setMtx(mtx);
  }
}

void AwardsMgr::placeTeamOf3() {
  for (s32 i = 0; i < 3; i++) {
    s32 slot = mWinners[i];
    if (slot == SLOT_NONE) {
      break;
    }
    EGG::Vector3f position = Vec3_add(sStandPosition, sOffset);
    s32 weightClass = getCharacterWeightClass(slot);
    switch (i + 1) {
    case 2:
      position.x -= sTeamOf3Offsets[weightClass];
      break;
    case 3:
      position.x += sTeamOf3Offsets[weightClass];
      break;
    }
    position.y += 100.0f;
    position.z += -100.0f;

    EGG::Matrix34f mtx;
    mtx.makeT(position);
    mModels[slot][mVariants[slot]]->setMtx(mtx);
    f32 scale = sShadowScales[getCharacterWeightClass(slot)];
    mtx.makeST(EGG::Vector3f(scale, scale, scale), position);
    mShadows[slot][mVariants[slot]]->setMtx(mtx);
  }
}

void AwardsMgr::placeLargeTeam() {
  EGG::Vector3f right = Vec3_add(sStandPosition, sOffset);
  right.x += 50.0f;
  right.y += 100.0f;
  right.z -= 145.0f;
  EGG::Vector3f left = right;
  left.x -= 100.0f;

  for (s32 i = 0; i < 6; i++) {
    s32 slot = mWinners[i];
    if (slot == SLOT_NONE) {
      break;
    }
    s32 weightClass = getCharacterWeightClass(slot);
    EGG::Vector3f position;
    if (mWinnerCount == 4) {
      switch (i + 1) {
      case 1:
        position = right;
        break;
      case 2:
        position = left;
        break;
      case 3:
        position = right;
        position.x += sSideOffsets[weightClass];
        break;
      case 4:
        position = left;
        position.x -= sSideOffsets[weightClass];
        break;
      }
    } else {
      switch (i + 1) {
      case 1:
        position = right;
        position.x += 70.0f;
        position.z += sFrontOffsets[weightClass];
        break;
      case 2:
        position = left;
        position.x -= 70.0f;
        position.z += sFrontOffsets[weightClass];
        break;
      case 3:
        position = right;
        break;
      case 4:
        position = left;
        break;
      case 5:
        position = right;
        position.x += sSideOffsets[weightClass];
        break;
      case 6:
        position = left;
        position.x -= sSideOffsets[weightClass];
        break;
      }
    }
    if (mWinnerCount == 6 && i + 1 == 3) {
      f32 radius = sRadii[weightClass];
      f32 otherRadius = sRadii[getCharacterWeightClass(mWinners[5])];
      f32 depth = square(radius + otherRadius) - square(right.x - left.x);
      if (depth > 0.0f) {
        position.z -= checkedSqrt(depth);
      }
    }

    EGG::Matrix34f mtx;
    mtx.makeT(position);
    mModels[slot][mVariants[slot]]->setMtx(mtx);
    f32 scale = sShadowScales[getCharacterWeightClass(slot)];
    mtx.makeST(EGG::Vector3f(scale, scale, scale), position);
    mShadows[slot][mVariants[slot]]->setMtx(mtx);
  }
}

void AwardsMgr::placeLosers() {
  EGG::Vector3f right = Vec3_add(sStandPosition, sOffset);
  right.x += sLoserOffsets[mMode];
  right.z += 700.0f;
  EGG::Vector3f left = Vec3_add(sStandPosition, sOffset);
  left.x -= sLoserOffsets[mMode];
  left.z += 700.0f;

  for (s32 i = 0; i < PLAYER_COUNT; i++) {
    s32 slot = mLosers[i];
    if (slot == SLOT_NONE) {
      break;
    }
    bool isLeft = i & 1;
    bool isOuter = (i >> 1) & 1;
    EGG::Vector3f& next = isLeft ? left : right;
    s32 weightClass = getCharacterWeightClass(slot);
    next.z += sLoserDepths[weightClass];
    EGG::Vector3f position = next;
    if (isOuter) {
      if (isLeft) {
        position.x -= 150.0f;
      } else {
        position.x += 150.0f;
      }
    }
    EGG::Matrix34f mtx;
    mtx.makeT(position);
    f32 angle = 1.5707964f;
    fn_1_2CEAD8(mtx, isLeft ? angle : -angle);
    mModels[slot][mVariants[slot]]->setMtx(mtx);
    f32 scale = sShadowScales[getCharacterWeightClass(slot)];
    mtx.makeST(EGG::Vector3f(scale, scale, scale), position);
    mShadows[slot][mVariants[slot]]->setMtx(mtx);
    next.z += sLoserDepths[weightClass];
  }
}

inline EGG::Vector3f::~Vector3f() {}
