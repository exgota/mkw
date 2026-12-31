// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/ModelCalc.hpp
#pragma once

#include "model/ModelDirector.hpp"

/// A model, and optionally a second one that the first depends on.
class ModelCalcBase {
public:
  ModelCalcBase(ModelDirector* model, ModelDirector* other);

  /// Copy the matrix of a node of the model.
  void getNodeMtx(EGG::Matrix34f* mtx, nw4r::g3d::ScnObj::ScnObjMtxType type,
                  const char* nodeName);
  void getNodeLocalMtx(EGG::Matrix34f* mtx, const char* nodeName);
  void getNodeWorldMtx(EGG::Matrix34f* mtx, const char* nodeName);

  /// Copy the matrix of a node of the other model.
  void getOtherNodeMtx(EGG::Matrix34f* mtx, nw4r::g3d::ScnObj::ScnObjMtxType type,
                       const char* nodeName);
  void getOtherNodeLocalMtx(EGG::Matrix34f* mtx, const char* nodeName);
  void getOtherNodeWorldMtx(EGG::Matrix34f* mtx, const char* nodeName);

  void getLocalMtx(EGG::Matrix34f* mtx);
  void setLocalMtx(const EGG::Matrix34f* mtx);
  void setWorldMtx(const EGG::Matrix34f* mtx);

protected:
  ModelDirector* mModel; // 0x00
  ModelDirector* mOther; // 0x04
};

/// Runs `calc` whenever the scene calculates the position of the model.
class ModelCalcCallback : public ModelCalcBase, public nw4r::g3d::IScnObjCallback {
public:
  ModelCalcCallback(ModelDirector* model, ModelDirector* other, nw4r::g3d::ScnObj::Timing timing);

  virtual void ExecCallback_CALC_WORLD(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* scnObj,
                                       u32 param, void* info);
  virtual void calc(u32 param) = 0;

protected:
  // The compiler keeps one more level of inlining in ModelCalcCBFaceLinked than in
  // ModelCalcCBBoneLinked, so there probably was a second set of constructors like this one.
  ModelCalcCallback(ModelDirector* model, ModelDirector* other);

private:
  void attach(ModelDirector* model);
  void attachDefault(ModelDirector* model);

#ifndef __MWERKS__
  u32 mVtablePadding; // MWCC gives this class a vtable pointer of its own
#endif
  nw4r::g3d::ScnObj::Timing mTiming; // 0x10
};
static_assert(sizeof(ModelCalcCallback) == 0x14);

/// Makes a model follow a node of another model.
class ModelCalcCBBoneLinked : public ModelCalcCallback {
public:
  enum Flag { FLAG_IGNORE_SCALE = 0x1 };

  ModelCalcCBBoneLinked(ModelDirector* model, ModelDirector* other, const char* nodeName);

  virtual void calc(u32 param);

protected:
  ModelCalcCBBoneLinked(const char* nodeName, ModelDirector* model, ModelDirector* other);

private:
  const char* mNodeName; // 0x14
  u16 mFlags;            // 0x18
};
static_assert(sizeof(ModelCalcCBBoneLinked) == 0x1c);

/// Makes the head of a Mii follow the face node of its driver.
class ModelCalcCBFaceLinked : public ModelCalcCBBoneLinked {
public:
  ModelCalcCBFaceLinked(ModelDirector* model, ModelDirector* other);
};
