// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/ModelCalc.hpp
#include "model/ModelCalc.hpp"

using nw4r::g3d::ScnObj;

ModelCalcBase::ModelCalcBase(ModelDirector* model, ModelDirector* other)
    : mModel(model), mOther(other) {}

void ModelCalcBase::getNodeMtx(EGG::Matrix34f* mtx, ScnObj::ScnObjMtxType type,
                               const char* nodeName) {
  u32 nodeId = mModel->getResMdl().GetResNode(nodeName).GetID();
  mModel->mCurScnMdl->getScnMdlSimple()->GetScnMtxPos(mtx, type, nodeId);
}

void ModelCalcBase::getNodeLocalMtx(EGG::Matrix34f* mtx, const char* nodeName) {
  getNodeMtx(mtx, ScnObj::MTX_LOCAL, nodeName);
}

void ModelCalcBase::getNodeWorldMtx(EGG::Matrix34f* mtx, const char* nodeName) {
  getNodeMtx(mtx, ScnObj::MTX_WORLD, nodeName);
}

void ModelCalcBase::getOtherNodeMtx(EGG::Matrix34f* mtx, ScnObj::ScnObjMtxType type,
                                    const char* nodeName) {
  u32 nodeId = mOther->getResMdl().GetResNode(nodeName).GetID();
  mOther->mCurScnMdl->getScnMdlSimple()->GetScnMtxPos(mtx, type, nodeId);
}

void ModelCalcBase::getOtherNodeLocalMtx(EGG::Matrix34f* mtx, const char* nodeName) {
  getOtherNodeMtx(mtx, ScnObj::MTX_LOCAL, nodeName);
}

void ModelCalcBase::getOtherNodeWorldMtx(EGG::Matrix34f* mtx, const char* nodeName) {
  getOtherNodeMtx(mtx, ScnObj::MTX_WORLD, nodeName);
}

void ModelCalcBase::getLocalMtx(EGG::Matrix34f* mtx) {
  mModel->mCurScnMdl->mScnObj->GetMtx(ScnObj::MTX_LOCAL, mtx);
}

void ModelCalcBase::setLocalMtx(const EGG::Matrix34f* mtx) {
  mModel->mCurScnMdl->mScnObj->SetMtx(ScnObj::MTX_LOCAL, mtx);
}

void ModelCalcBase::setWorldMtx(const EGG::Matrix34f* mtx) {
  mModel->mCurScnMdl->mScnObj->SetMtx(ScnObj::MTX_WORLD, mtx);
}

inline void ModelCalcCallback::attach(ModelDirector* model) {
  for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
    ScnObj* scnObj = model->getScnMdl(i)->mScnObj;
    scnObj->SetScnObjCallback(this);
    scnObj->EnableScnObjCallbackExecOp(ScnObj::EXECOP_CALC_WORLD);
    scnObj->EnableScnObjCallbackTiming(mTiming);
  }
}

inline void ModelCalcCallback::attachDefault(ModelDirector* model) {
  mTiming = ScnObj::CALLBACK_TIMING_B;
  attach(model);
}

ModelCalcCallback::ModelCalcCallback(ModelDirector* model, ModelDirector* other,
                                     ScnObj::Timing timing)
    : ModelCalcBase(model, other), mTiming(timing) {
  attach(model);
}

inline ModelCalcCallback::ModelCalcCallback(ModelDirector* model, ModelDirector* other)
    : ModelCalcBase(model, other) {
  attachDefault(model);
}

void ModelCalcCallback::ExecCallback_CALC_WORLD(ScnObj::Timing timing, ScnObj*, u32 param, void*) {
  if (timing == mTiming) {
    calc(param);
  }
}

ModelCalcCBBoneLinked::ModelCalcCBBoneLinked(ModelDirector* model, ModelDirector* other,
                                             const char* nodeName)
    : ModelCalcCallback(model, other, ScnObj::CALLBACK_TIMING_B), mNodeName(nodeName), mFlags(0) {}

void ModelCalcCBBoneLinked::calc(u32) {
  EGG::Matrix34f nodeMtx;
  EGG::Matrix34f localMtx;
  EGG::Matrix34f worldMtx;
  EGG::Matrix34f scaleMtx;

  getOtherNodeWorldMtx(&nodeMtx, mNodeName);
  if (mFlags & FLAG_IGNORE_SCALE) {
    for (int i = 0; i < 3; i++) {
      EGG::Vector3f axis;
      const EGG::Matrix34f& source = nodeMtx;
      source.getBase(i, axis);
      if (axis.normalise()) {
        EGG::Matrix34f& mtx = nodeMtx;
        mtx.setBase(i, axis);
      }
    }
  }

  getLocalMtx(&localMtx);
  EGG::Vector3f scale;
  ((nw4r::g3d::ScnLeaf*)mModel->mCurScnMdl->mScnObj)->GetScale(&scale);
  scaleMtx.makeS(scale);
  nodeMtx.multiplyTo(localMtx, worldMtx);
  worldMtx.multiplyTo(scaleMtx, worldMtx);
  setWorldMtx(&worldMtx);
}

inline ModelCalcCBBoneLinked::ModelCalcCBBoneLinked(const char* nodeName, ModelDirector* model,
                                                    ModelDirector* other)
    : ModelCalcCallback(model, other), mNodeName(nodeName), mFlags(0) {}

ModelCalcCBFaceLinked::ModelCalcCBFaceLinked(ModelDirector* model, ModelDirector* other)
    : ModelCalcCBBoneLinked("face_1", model, other) {}
