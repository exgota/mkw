#pragma once

#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"

namespace Kart {
class KartObject;
}

/// The stack of coins over a player's head in a coin battle, as high as the number of coins that the player has.
class ObjPileCoin : public ObjectCollidable {
public:
  explicit ObjPileCoin(u8 playerId);
  virtual ~ObjPileCoin();

  virtual void onStart();
  virtual void setVisible(bool visible) { Object::setVisible(visible && !mIsHidden); }
  virtual void vf18();
  virtual void loadModels();

  virtual u32 getPropertiesBitfield() { return 0; }
  virtual void vfEc() {}
  virtual void loadCollision() {}
  virtual u16 getId() const { return 0x77; }
  virtual void loadClipInfo() {}
  virtual void loadAnimations() {
    const char* names[] = {"pile_coin"};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    u8 blends[] = {false};
    linkAnimations(names, types, 1, blends);
  }
  virtual void loadShadow() {}
  virtual const char* getSubFileName() const;
  virtual const char* getBrresName() const;

  void hide() { mIsHidden = true; }

private:
  u8 mScreenCount;         // 0xb0
  u8 mPlayerId;            // 0xb1
  bool mIsLocal;           // 0xb2
  EGG::Vector3f mForward;  // 0xb4
  Kart::KartObject* mKart; // 0xc0
  EGG::Vector3f mOffset;   // 0xc4, from the kart
  bool mIsHidden;          // 0xd0
};
static_assert(sizeof(ObjPileCoin) == 0xd4);

inline const char* ObjPileCoin::getSubFileName() const { return "pile_coin"; }
inline const char* ObjPileCoin::getBrresName() const { return "coin"; }
