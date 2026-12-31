// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggFogManager.cpp

#pragma legacy_struct_alignment on
#include <egg/gfx/eggFogManager.hpp>

namespace EGG {

FogManager::FogManager(u16 num) : mFlags(0), mCount(num), mCount2(num) {
  mpFog = new Fog*[num];
  for (int i = 0; i < mCount; i++) {
    mpFog[i] = new Fog();
  }
}

void FogManager::Calc() {
  if (!(mFlags & 4)) {
    mFlags |= 4;
  }
}

void FogManager::LoadScreenClip(Screen& rScreen) {
  for (int i = 0; i < mCount; i++) {
    mpFog[i]->mNearZ = rScreen.mNearZ;
    mpFog[i]->mFarZ = rScreen.mFarZ;
  }
}

void FogManager::CopyToG3D(nw4r::g3d::ScnRoot* pScnRoot) const {
  for (int i = 0; i < mCount; i++) {
    mpFog[i]->CopyToG3D(pScnRoot->GetFog(i));
  }
}

const char* FogManager::GetBinaryExtension() const {
  return "bfog";
}

const char* FogManager::GetBinaryType() const {
  return "FOGM";
}

void FogManager::SetBinaryInner(const Bin& rBinary) {
  if (rBinary.mHeader.version != 0) {
    return;
  }

  u32 loopMax =
      rBinary.mData.mCount >= mCount2 ? mCount2 : rBinary.mData.mCount;
  const IBinary<Fog>::Bin* pBin = rBinary.mData.mFog;
  for (u16 i = 0; i < loopMax; i++) {
    mpFog[i]->SetBinary(&pBin[i]);
  }
}

void FogManager::GetBinaryInner(Bin* pBinary) const {
  u16 count = mCount2;
  pBinary->mData.mCount = count;
  IBinary<Fog>::Bin* pBin = pBinary->mData.mFog;
  for (u16 i = 0; i < count; i++) {
    mpFog[i]->GetBinary(&pBin[i]);
  }
}

void FogManager::DoubleBuffered() {}

} // namespace EGG
