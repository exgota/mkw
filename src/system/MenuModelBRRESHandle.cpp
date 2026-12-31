// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/Menu/MenuModelMgr.hpp and
// 3D/Model/Menu/MenuDriverModel.hpp
#include "system/MenuModelBRRESHandle.hpp"

#include "model/AnmDirector.hpp"
#include "system/ResourceManager.hpp"
#include "ui/section/SectionMgr.hpp"

using System::ResourceManager;

extern "C" {
void Panic(const char* file, int line, const char* message, ...);

/// Formats into a buffer that the next call uses again
const char* GetPath(const char* format, ...);
/// True in all battle modes
bool IsBattle();
// The vehicle whose animation a driver uses: on a kart, on a bike and on a sport bike
s32 fn_1_321AA4(s32 character);
s32 fn_1_321AFC(s32 character);
s32 fn_1_321B54(s32 character);
}

enum { ARCHIVE_MII_BODIES = 2, ARCHIVE_DRIVERS = 6, ARCHIVE_BACK_MODELS = 8 };
enum { TEAM_BLUE = 1 };
enum { SOUND_ARCHIVE_NONE = 9 };

enum DriverAnimation {
  DRIVER_ANIMATION_LOOP_CHR,
  DRIVER_ANIMATION_LOOP_TEX_PAT,
  DRIVER_ANIMATION_LOOP_TEX_SRT,
  DRIVER_ANIMATION_CHOSEN_CHR,
  DRIVER_ANIMATION_CHOSEN_TEX_PAT,
  DRIVER_ANIMATION_CHOSEN_TEX_SRT,
};

enum RideAnimation { RIDE_ANIMATION_WINK, RIDE_ANIMATION_KART, RIDE_ANIMATION_BIKE, RIDE_ANIMATION_SPORT_BIKE };

MenuModelBRRESHandle::MenuModelBRRESHandle() : mResFile(nullptr) {}

MenuModelBRRESHandle::~MenuModelBRRESHandle() {}

void MenuModelBRRESHandle::bind(void*& data, const char* name) {
  mResFile = nw4r::g3d::ResFile(data);
  ModelDirector::bind(mResFile, name, nullptr, 0);
}

bool MenuModelBRRESHandle::bindDriver(s32 character) {
  bool found = false;
  s32 model = character;
  switch (character) {
  case UI::PEACH:
    model = UI::PEACH_BIKER;
    break;
  case UI::DAISY:
    model = UI::DAISY_BIKER;
    break;
  case UI::ROSALINA:
    model = UI::ROSALINA_BIKER;
    break;
  }

  const char* name;
  if ((UI::SectionMgr::sInstance->mCurSection->getSectionId() == UI::SECTION_CONGRATULATIONS ||
       UI::SectionMgr::sInstance->mCurSection->getSectionId() == UI::SECTION_CONGRATULATIONS_COMPLETE) &&
      character >= UI::MII_S_A_MALE) {
    bool isMale = false;
    if (UI::SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(0) != nullptr &&
        UI::SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(0)->mInfo.sex == RFLSex_Male) {
      isMale = true;
    }
    name = isMale ? "ma_mii_m.brres" : "ma_mii_f.brres";
    void* data = ResourceManager::getInstance()->getFile(ARCHIVE_MII_BODIES, name, nullptr);
    if (data != nullptr) {
      bind(data, name);
      found = true;
    }
  } else {
    name = GetPath("%s.brres", System::getCharacterName((System::CharacterId)model));
    void* data = ResourceManager::getInstance()->getFile(ARCHIVE_DRIVERS, name, nullptr);
    if (data != nullptr) {
      bind(data, name);
      found = true;
    }
  }
  return found;
}

bool MenuModelBRRESHandle::bindKart(u8 playerIdx, s32 vehicle, s32 team) {
  bool found = false;
  const char* name = GetPath("%s.brres", System::getVehicleName((System::VehicleId)vehicle));
  if (IsBattle()) {
    if (team == TEAM_BLUE) {
      name = GetPath("%s_blue.brres", System::getVehicleName((System::VehicleId)vehicle));
    } else {
      name = GetPath("%s_red.brres", System::getVehicleName((System::VehicleId)vehicle));
    }
  }
  void* data = ResourceManager::getInstance()->getKartArchiveFile(playerIdx, name, nullptr);
  if (data != nullptr) {
    bind(data, name);
    found = true;
  }
  return found;
}

bool MenuModelBRRESHandle::bindBack(u8 backModel) {
  const char* names[BACK_MODEL_COUNT] = {"stop_watch", "trophy_kinoko", "flag", "baloon"};
  void* data = nullptr;
  bool found = false;
  const char* name = GetPath("%s.brres", names[backModel]);
  data = ResourceManager::getInstance()->getFile(ARCHIVE_BACK_MODELS, name, nullptr);
  if (data != nullptr) {
    bind(data, name);
    found = true;
  }
  return found;
}

bool MenuModelBRRESHandle::loadDriver(ModelDirector* model, s32 character) {
  bool loaded = false;
  const char* name = "model";
  if (ModelDirector::hasModel(name, mResFile)) {
    if (character < UI::MII_S_A_MALE) {
      model->load(name, mResFile, nullptr);
    } else {
      model->loadWithOption(name, mResFile, 0x100, nullptr);
    }

    DriverModelAnmCalculator loop;
    loop.determine(character, -1, DriverModelAnmCalculator::KIND_LOOP);
    if (mResFile.GetResAnmChr(loop.mName).IsValid()) {
      model->linkAnimation(DRIVER_ANIMATION_LOOP_CHR, mResFile, loop.mName, ANM_TYPE_CHR, true, nullptr,
                           SOUND_ARCHIVE_NONE);
      model->getAnmDirector()->play(DRIVER_ANIMATION_LOOP_CHR, 0.0f, 1.0f);
    } else {
      model->linkEmptyAnimation(DRIVER_ANIMATION_LOOP_CHR);
    }
    if (mResFile.GetResAnmTexPat(loop.mName).IsValid()) {
      model->linkAnimation(DRIVER_ANIMATION_LOOP_TEX_PAT, mResFile, loop.mName, ANM_TYPE_TEX_PAT, true, nullptr,
                           SOUND_ARCHIVE_NONE);
    } else {
      model->linkEmptyAnimation(DRIVER_ANIMATION_LOOP_TEX_PAT);
    }
    if (mResFile.GetResAnmTexSrt(loop.mName).IsValid()) {
      model->linkAnimation(DRIVER_ANIMATION_LOOP_TEX_SRT, mResFile, loop.mName, ANM_TYPE_TEX_SRT, true, nullptr,
                           SOUND_ARCHIVE_NONE);
    } else {
      model->linkEmptyAnimation(DRIVER_ANIMATION_LOOP_TEX_SRT);
    }

    DriverModelAnmCalculator chosen;
    chosen.determine(character, -1, DriverModelAnmCalculator::KIND_CHOSEN);
    if (mResFile.GetResAnmChr(chosen.mName).IsValid()) {
      model->linkAnimation(DRIVER_ANIMATION_CHOSEN_CHR, mResFile, chosen.mName, ANM_TYPE_CHR, true, nullptr,
                           SOUND_ARCHIVE_NONE);
    } else {
      model->linkEmptyAnimation(DRIVER_ANIMATION_CHOSEN_CHR);
    }
    if (mResFile.GetResAnmTexPat(chosen.mName).IsValid()) {
      model->linkAnimation(DRIVER_ANIMATION_CHOSEN_TEX_PAT, mResFile, chosen.mName, ANM_TYPE_TEX_PAT, true, nullptr,
                           SOUND_ARCHIVE_NONE);
    } else {
      model->linkEmptyAnimation(DRIVER_ANIMATION_CHOSEN_TEX_PAT);
    }
    if (mResFile.GetResAnmTexSrt(chosen.mName).IsValid()) {
      model->linkAnimation(DRIVER_ANIMATION_CHOSEN_TEX_SRT, mResFile, chosen.mName, ANM_TYPE_TEX_SRT, true, nullptr,
                           SOUND_ARCHIVE_NONE);
    } else {
      model->linkEmptyAnimation(DRIVER_ANIMATION_CHOSEN_TEX_SRT);
    }
    loaded = true;
  }
  return loaded;
}

void MenuModelBRRESHandle::linkDriverAnimations(s32 playerIdx, ModelDirector* model, s32 character) {
  const char* name = "driver_anim.brres";
  void* data = ResourceManager::getInstance()->getKartArchiveFile((u8)playerIdx, name, nullptr);
  if (data != nullptr) {
    mResFile = nw4r::g3d::ResFile(data);
    mResFile.Init();
  }

  DriverModelAnmCalculator wink;
  wink.determine(character, -1, DriverModelAnmCalculator::KIND_WINK);
  if (mResFile.GetResAnmTexPat(wink.mName).IsValid()) {
    model->linkAnimation(RIDE_ANIMATION_WINK, mResFile, wink.mName, ANM_TYPE_TEX_PAT, false, nullptr,
                         SOUND_ARCHIVE_NONE);
  } else {
    model->linkEmptyAnimation(RIDE_ANIMATION_WINK);
  }

  DriverModelAnmCalculator kart;
  kart.determine(character, fn_1_321AA4(character), DriverModelAnmCalculator::KIND_LOOP);
  if (mResFile.GetResAnmChr(kart.mName).IsValid()) {
    model->linkAnimation(RIDE_ANIMATION_KART, mResFile, kart.mName, ANM_TYPE_CHR, false, nullptr,
                         SOUND_ARCHIVE_NONE);
  } else {
    // A mistake in the original, RIDE_ANIMATION_KART stays empty.
    model->linkEmptyAnimation(RIDE_ANIMATION_WINK);
  }

  DriverModelAnmCalculator bike;
  bike.determine(character, fn_1_321AFC(character), DriverModelAnmCalculator::KIND_LOOP);
  if (mResFile.GetResAnmChr(bike.mName).IsValid()) {
    model->linkAnimation(RIDE_ANIMATION_BIKE, mResFile, bike.mName, ANM_TYPE_CHR, false, nullptr,
                         SOUND_ARCHIVE_NONE);
  } else {
    model->linkEmptyAnimation(RIDE_ANIMATION_BIKE);
  }

  DriverModelAnmCalculator sportBike;
  sportBike.determine(character, fn_1_321B54(character), DriverModelAnmCalculator::KIND_LOOP);
  if (mResFile.GetResAnmChr(sportBike.mName).IsValid()) {
    model->linkAnimation(RIDE_ANIMATION_SPORT_BIKE, mResFile, sportBike.mName, ANM_TYPE_CHR, false, nullptr,
                         SOUND_ARCHIVE_NONE);
  } else {
    model->linkEmptyAnimation(RIDE_ANIMATION_SPORT_BIKE);
  }
}

bool MenuModelBRRESHandle::loadKart(ModelDirector* model, s32 team) {
  bool loaded = false;
  const char* name = "menu";
  const char* teamColor = nullptr;
  if (IsBattle()) {
    teamColor = team == TEAM_BLUE ? "blue" : "red";
  }

  if (ModelDirector::hasModel(name, mResFile)) {
    model->load(name, mResFile, nullptr);
    if (mResFile.GetResAnmTexPat(teamColor).IsValid()) {
      model->linkAnimation(0, mResFile, teamColor, ANM_TYPE_TEX_PAT, true, nullptr, SOUND_ARCHIVE_NONE);
      f32 frame = 0.0f;
      switch (UI::SectionMgr::sInstance->mCurSection->getSectionId()) {
      case UI::SECTION_P1_WIFI:
      case UI::SECTION_P1_WIFI_FROM_FROOM_RACE:
      case UI::SECTION_P1_WIFI_FROM_FIND_FRIEND:
      case UI::SECTION_P2_WIFI:
      case 0x5c:
      case 0x5d:
      case UI::SECTION_FRIENDS_LIST_1:
      case UI::SECTION_FRIENDS_LIST_2:
        frame = 1.0f;
        break;
      }
      model->getAnmDirector()->play(0, frame, 0.0f);
    } else {
      model->linkEmptyAnimation(0);
    }
    loaded = true;
  }
  return loaded;
}

bool MenuModelBRRESHandle::loadBack(ModelDirector* model) {
  bool loaded = false;
  const char* name = "model";
  if (ModelDirector::hasModel(name, mResFile)) {
    model->load(name, mResFile, nullptr);
    const char* animation = "loop";
    if (mResFile.GetResAnmChr(animation).IsValid()) {
      model->linkAnimation(0, mResFile, animation, ANM_TYPE_CHR, false, nullptr, SOUND_ARCHIVE_NONE);
    } else {
      model->linkEmptyAnimation(0);
    }
    loaded = true;
  }
  return loaded;
}

bool MenuModelBRRESHandle::hasModel(const char* name) { return ModelDirector::hasModel(name, mResFile); }
