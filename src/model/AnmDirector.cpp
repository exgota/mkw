// Animations of a model: links them from the model's file, plays them and fades between them.

#include "model/AnmDirector.hpp"
#include "model/ScnMgr.hpp"
#include "system/ResourceManager.hpp"

using namespace nw4r::g3d;

extern "C" const char* GetPath(const char* format, ...);

static inline f32 clamp(f32 x, f32 low, f32 high) { return x > high ? high : (x < low ? low : x); }

// Only skeletal animations have weights. The others switch over at once.
static inline void setChildWeight(AnmObj* blend, int idx, f32 weight) {}
static inline void setChildWeight(AnmObjChrBlend* blend, int idx, f32 weight) {
  blend->SetWeight(idx, weight);
}
static inline f32 getChildWeight(AnmObj* blend, int idx) { return 0.0f; }
static inline f32 getChildWeight(AnmObjChrBlend* blend, int idx) { return blend->GetWeight(idx); }

template <typename TRes>
class AnmHolderOf : public AnmHolder {
public:
  AnmHolderOf(TRes* res, void* soundFile) : AnmHolder(res, soundFile), mRes(res) {}

  virtual f32 getFrame() const;
  virtual void setFrame(f32 frame);
  virtual void setFrameAndUpdateRate(f32 rate);
  virtual f32 getFrameCount() const;
  virtual u32 isLooped() const;
  virtual f32 getUpdateRate() const;
  virtual void setUpdateRate(f32 rate);

  TRes* mRes; // 0x1c
};

template <typename TRes>
f32 AnmHolderOf<TRes>::getFrame() const { return mRes->GetFrame(); }

template <typename TRes>
void AnmHolderOf<TRes>::setFrame(f32 frame) { mRes->SetFrame(frame); }

template <typename TRes>
void AnmHolderOf<TRes>::setFrameAndUpdateRate(f32 rate) {
  setUpdateRate(0.0f);
  setFrame(rate);
}

template <typename TRes>
f32 AnmHolderOf<TRes>::getFrameCount() const { return mRes->GetResAnm().GetNumFrame(); }

template <typename TRes>
u32 AnmHolderOf<TRes>::isLooped() const { return mRes->GetResAnm().GetAnmPolicy(); }

template <typename TRes>
f32 AnmHolderOf<TRes>::getUpdateRate() const { return mRes->GetUpdateRate(); }

template <typename TRes>
void AnmHolderOf<TRes>::setUpdateRate(f32 rate) { mRes->SetUpdateRate(rate); }

template <typename TBlend, typename TRes>
class AnmBlendHolderOf : public AnmBlendHolder {
public:
  AnmBlendHolderOf(AnmType type, TBlend* blend) : AnmBlendHolder(type, blend) {}

  virtual ~AnmBlendHolderOf();
  virtual void setWeight(int idx, f32 weight);
  virtual f32 getWeight(int idx);
  virtual void start(AnmHolder* previous, AnmHolder* next, bool stopPrevious);
  virtual void attach(AnmHolder* holder, int idx);
  virtual void setBlend(f32 weight);
  virtual bool update();
  virtual void detachAll();

private:
  TBlend* getBlend() { return G3dObj::DynamicCast<TBlend>(mAnmObj); }
};

template <typename TBlend, typename TRes>
AnmBlendHolderOf<TBlend, TRes>::~AnmBlendHolderOf() {}

template <typename TBlend, typename TRes>
void AnmBlendHolderOf<TBlend, TRes>::setWeight(int idx, f32 weight) {
  setChildWeight(getBlend(), idx, weight);
}

template <typename TBlend, typename TRes>
f32 AnmBlendHolderOf<TBlend, TRes>::getWeight(int idx) { return getChildWeight(getBlend(), idx); }

template <typename TBlend, typename TRes>
void AnmBlendHolderOf<TBlend, TRes>::start(AnmHolder* previous, AnmHolder* next,
                                           bool stopPrevious) {
  TRes* nextObj = G3dObj::DynamicCast<TRes>(next->mAnmObj);
  TBlend* blend = G3dObj::DynamicCast<TBlend>(mAnmObj);
  TRes* previousObj = nullptr;
  if (previous) {
    previousObj = G3dObj::DynamicCast<TRes>(previous->mAnmObj);
  }

  blend->DetachAll();
  if (previousObj == nullptr) {
    blend->Attach(0, nextObj);
    setWeight(0, 1.0f);
  } else {
    blend->Attach(0, previousObj);
    blend->Attach(1, nextObj);
    setWeight(0, 1.0f);
    setWeight(1, 0.0f);
    if (stopPrevious) {
      previousObj->SetUpdateRate(0.0f);
    }
  }
  nextObj->SetUpdateRate(1.0f);
}

template <typename TBlend, typename TRes>
void AnmBlendHolderOf<TBlend, TRes>::attach(AnmHolder* holder, int idx) {
  TBlend* blend = G3dObj::DynamicCast<TBlend>(mAnmObj);
  blend->Attach(idx, G3dObj::DynamicCast<TRes>(holder->mAnmObj));
}

template <typename TBlend, typename TRes>
void AnmBlendHolderOf<TBlend, TRes>::setBlend(f32 weight) {
  TBlend* blend = G3dObj::DynamicCast<TBlend>(mAnmObj);
  if (blend->GetChild(1)) {
    blend->GetChild(0);
    setWeight(0, 1.0f - weight);
    setWeight(1, weight);
  }
}

template <typename TBlend, typename TRes>
bool AnmBlendHolderOf<TBlend, TRes>::update() {
  bool done = false;
  TBlend* blend = getBlend();
  if (blend->GetChild(1)) {
    blend->GetChild(0);
    f32 weight = getWeight(1);
    weight = clamp(weight + mStep, 0.0f, 1.0f);
    setWeight(0, 1.0f - weight);
    setWeight(1, weight);
    if (1.0f == weight) {
      blend->DetachAll();
      done = true;
    }
  }
  return done;
}

template <typename TBlend, typename TRes>
void AnmBlendHolderOf<TBlend, TRes>::detachAll() { getBlend()->DetachAll(); }

typedef AnmBlendHolderOf<AnmObjChrBlend, AnmObjChrRes> AnmChrBlendHolder;
typedef AnmHolderOf<AnmObjChrRes> AnmChrHolder;
typedef AnmBlendHolderOf<AnmObjMatClrOverride, AnmObjMatClrRes> AnmMatClrBlendHolder;
typedef AnmHolderOf<AnmObjMatClrRes> AnmMatClrHolder;
typedef AnmBlendHolderOf<AnmObjTexSrtOverride, AnmObjTexSrtRes> AnmTexSrtBlendHolder;
typedef AnmHolderOf<AnmObjTexSrtRes> AnmTexSrtHolder;
typedef AnmBlendHolderOf<AnmObjTexPatOverride, AnmObjTexPatRes> AnmTexPatBlendHolder;
typedef AnmHolderOf<AnmObjTexPatRes> AnmTexPatHolder;
typedef AnmBlendHolderOf<AnmObjShpBlend, AnmObjShpRes> AnmShpBlendHolder;
typedef AnmHolderOf<AnmObjShpRes> AnmShpHolder;

// These also decide the order of the vtables: the last class comes first.
static_assert(sizeof(AnmChrBlendHolder) == 0x18);
static_assert(sizeof(AnmChrHolder) == 0x20);
static_assert(sizeof(AnmMatClrBlendHolder) == 0x18);
static_assert(sizeof(AnmMatClrHolder) == 0x20);
static_assert(sizeof(AnmTexSrtBlendHolder) == 0x18);
static_assert(sizeof(AnmTexSrtHolder) == 0x20);
static_assert(sizeof(AnmTexPatBlendHolder) == 0x18);
static_assert(sizeof(AnmTexPatHolder) == 0x20);
static_assert(sizeof(AnmShpBlendHolder) == 0x18);
static_assert(sizeof(AnmShpHolder) == 0x20);

AnmHolder::AnmHolder(AnmObj* anmObj, void* soundFile)
    : mType(ANM_TYPE_CHR), mIdx(0), mAnmObj(anmObj), mSoundFile(soundFile) {}

AnmDirector::AnmDirector(ModelDirector* parent)
    : mParent(parent), mModel(nullptr), mActive(nullptr), mPrevious(nullptr), mBlends(nullptr),
      mSoundActor(nullptr), mNextIdx(-1), mFlags(0) {
  nw4r::ut::List_Init(&mAnms, offsetof(AnmHolder, mNode));
  nw4r::ut::List_Init(&mBlendList, offsetof(AnmBlendHolder, mNode));
  mActive = new (mParent->getScene()->mHeap, 4) AnmHolder*[ANM_TYPE_COUNT];
  mPrevious = new (mParent->getScene()->mHeap, 4) AnmHolder*[ANM_TYPE_COUNT];
  for (int i = 0; i < ANM_TYPE_COUNT; i++) {
    mPrevious[i] = nullptr;
    mActive[i] = nullptr;
  }
}

void AnmDirector::appendAnm(AnmHolder* holder) { nw4r::ut::List_Append(&mAnms, holder); }

void AnmDirector::appendBlend(AnmBlendHolder* blend) { nw4r::ut::List_Append(&mBlendList, blend); }

void AnmDirector::setBlendStep(AnmType type, f32 step) {
  if (mBlends && mBlends[type]) {
    mBlends[type]->mStep = step;
  }
}

f32 AnmDirector::getBlendStep(AnmType type) const {
  f32 step = 0.0f;
  if (mBlends && mBlends[type]) {
    step = mBlends[type]->mStep;
  }
  return step;
}

void AnmDirector::setBlendWeight(AnmType type, f32 weight) {
  if (mBlends && mBlends[type]) {
    mBlends[type]->setBlend(weight);
  }
}

void AnmDirector::detachAllFromBlend(AnmType type) {
  if (mBlends && mBlends[type]) {
    mBlends[type]->detachAll();
  }
}

void AnmDirector::detachAllFromBlend(u16 idx) { detachAllFromBlend(getAnm(idx)->mType); }

template <typename TBlend, typename TRes>
static inline void bindToBlend(AnmDirector* director, AnmType type, TRes* res, ResMdl model) {
  TBlend* blendObj = G3dObj::DynamicCast<TBlend>(director->mBlends[type]->mAnmObj);
  blendObj->DetachAll();
  blendObj->Attach(0, res);
  director->mBlends[type]->setWeight(0, 1.0f);
  AnmBlendHolder* holder = director->mBlends[type];
  holder->mAnmObj->Bind(model);
}

template <typename TRes, typename TBlend, typename TResAnm>
static inline AnmHolder* createHolder(AnmDirector* director, TResAnm anm, EGG::Heap* heap,
                                      MEMAllocator* allocator, const ResMdl& m, AnmType type,
                                      bool blend, void* soundFile) {
  ResMdl model = m;
  u32 size = 0;
  director->createBlends(blend);
  TRes* res = TRes::Construct(allocator, &size, anm, model, false);
  if (blend && director->mBlends[type] == nullptr) {
    TBlend* blendObj = TBlend::Construct(allocator, &size, model, 4);
    AnmBlendHolder* holder = new (heap, 4) AnmBlendHolderOf<TBlend, TRes>(type, blendObj);
    director->appendBlend(holder);
    director->mBlends[type] = holder;
  }
  if (blend) {
    bindToBlend<TBlend>(director, type, res, model);
  } else {
    res->Bind(model);
  }
  return new (heap, 4) AnmHolderOf<TRes>(res, soundFile);
}

void AnmDirector::linkAnimation(u16 idx, EGG::Heap* heap, EGG::Allocator* allocator, ResMdl model,
                                ResFile file, const char* name, AnmType type, bool blend,
                                const char* soundFile, s32 soundArchive, u8 playerIdx) {
  createBlends(blend);
  AnmHolder* holder = nullptr;
  switch (type) {
  case ANM_TYPE_CHR: {
    void* sound = getSoundFile(type, name, soundFile, soundArchive, playerIdx);
    holder = createHolder<AnmObjChrRes, AnmObjChrBlend>(
        this, file.GetResAnmChr(name), heap, allocator, model, type, blend, sound);
    break;
  }
  case ANM_TYPE_CLR: {
    holder = createHolder<AnmObjMatClrRes, AnmObjMatClrOverride>(
        this, file.GetResAnmClr(name), heap, allocator, model, type, blend, nullptr);
    break;
  }
  case ANM_TYPE_TEX_SRT: {
    holder = createHolder<AnmObjTexSrtRes, AnmObjTexSrtOverride>(
        this, file.GetResAnmTexSrt(name), heap, allocator, model, type, blend, nullptr);
    break;
  }
  case ANM_TYPE_TEX_PAT: {
    holder = createHolder<AnmObjTexPatRes, AnmObjTexPatOverride>(
        this, file.GetResAnmTexPat(name), heap, allocator, model, type, blend, nullptr);
    break;
  }
  case ANM_TYPE_SHP: {
    holder = createHolder<AnmObjShpRes, AnmObjShpBlend>(
        this, file.GetResAnmShp(name), heap, allocator, model, type, blend, nullptr);
    break;
  }
  }
  holder->mType = type;
  holder->mIdx = idx;
  appendAnm(holder);
}

AnmDirector::~AnmDirector() {}

template <typename TRes, typename TBlend, typename TResAnm>
static inline AnmHolder* createIdxHolder(AnmDirector* director, TResAnm anm, EGG::Heap* heap,
                                         MEMAllocator* allocator, ResMdl model, AnmType type,
                                         int childCount) {
  u32 size = 0;
  TRes* res = TRes::Construct(allocator, &size, anm, model, false);
  if (director->mBlends[type] == nullptr) {
    TBlend* blendObj = TBlend::Construct(allocator, &size, model, childCount);
    AnmBlendHolder* holder = new (heap, 4) AnmBlendHolderOf<TBlend, TRes>(type, blendObj);
    director->appendBlend(holder);
    director->mBlends[type] = holder;
  }
  res->Bind(model);
  return new (heap, 4) AnmHolderOf<TRes>(res, nullptr);
}

void AnmDirector::linkAnimation(u16 idx, EGG::Heap* heap, EGG::Allocator* allocator, ResMdl model,
                                ResFile file, u32 fileIdx, AnmType type) {
  createBlends(true);
  AnmHolder* holder = nullptr;
  switch (type) {
  case ANM_TYPE_CHR: {
    ResAnmChr anm = file.GetResAnmChr(fileIdx);
    holder = createIdxHolder<AnmObjChrRes, AnmObjChrBlend>(
        this, anm, heap, allocator, model, type, 4);
    break;
  }
  case ANM_TYPE_CLR: {
    ResAnmClr anm = file.GetResAnmClr(fileIdx);
    holder = createIdxHolder<AnmObjMatClrRes, AnmObjMatClrOverride>(
        this, anm, heap, allocator, model, type, 4);
    break;
  }
  case ANM_TYPE_TEX_SRT: {
    ResAnmTexSrt anm = file.GetResAnmTexSrt(fileIdx);
    holder = createIdxHolder<AnmObjTexSrtRes, AnmObjTexSrtOverride>(
        this, anm, heap, allocator, model, type, 8);
    break;
  }
  case ANM_TYPE_TEX_PAT: {
    ResAnmTexPat anm = file.GetResAnmTexPat(fileIdx);
    holder = createIdxHolder<AnmObjTexPatRes, AnmObjTexPatOverride>(
        this, anm, heap, allocator, model, type, 4);
    break;
  }
  case ANM_TYPE_SHP: {
    ResAnmShp anm = file.GetResAnmShp(fileIdx);
    holder = createIdxHolder<AnmObjShpRes, AnmObjShpBlend>(
        this, anm, heap, allocator, model, type, 4);
    break;
  }
  }
  holder->mType = type;
  holder->mIdx = idx;
  appendAnm(holder);
  attachToBlendAndPlay(idx, fileIdx, 0.0f, 1.0f);
}

static inline AnmHolder* createNodeHolder(ResAnmChr anm, EGG::Heap* heap, MEMAllocator* allocator,
                                          ResMdl model, const char* nodeName, int excludeNode) {
  u32 size = 0;
  AnmObjChrRes* res = AnmObjChrRes::Construct(allocator, &size, anm, model, false);
  ResNode node = model.GetResNode(nodeName);
  if (excludeNode == 0) {
    res->Bind(model, node.GetID(), AnmObjChr::BIND_PARTIAL);
  } else if (excludeNode == 1) {
    res->Bind(model);
    res->Release(model, node.GetID(), AnmObjChr::BIND_PARTIAL);
  }
  return new (heap, 4) AnmChrHolder(res, nullptr);
}

void AnmDirector::linkNodeAnimation(u16 idx, EGG::Heap* heap, EGG::Allocator* allocator,
                                    ResMdl model, ResFile file, const char* name, AnmType type,
                                    const char* nodeName, int excludeNode) {
  AnmHolder* holder = nullptr;
  switch (type) {
  case ANM_TYPE_CHR: {
    ResAnmChr anm = file.GetResAnmChr(name);
    holder = createNodeHolder(anm, heap, allocator, model, nodeName, excludeNode);
    break;
  }
  }
  holder->mType = type;
  holder->mIdx = idx;
  appendAnm(holder);
}

void* AnmDirector::getSoundFile(AnmType type, const char* name, const char* soundFile, s32 archive,
                                u8 playerIdx) {
  void* file = nullptr;
  if (soundFile && type == ANM_TYPE_CHR) {
    const char* path = GetPath("%s/%s.brasd", soundFile, name);
    if (archive == 9) {
      file = System::ResourceManager::spInstance.nonvol->getKartArchiveFile(playerIdx, path, nullptr);
    } else if (archive == 10) {
      file = System::ResourceManager::spInstance.nonvol->getKartArchiveFile(playerIdx, path, nullptr);
    } else {
      void* sharedFile = System::ResourceManager::spInstance.nonvol->getFile(archive, path, nullptr);
      file = sharedFile;
    }
  }
  return file;
}

void AnmDirector::linkEmptyAnimation(u16 idx) {
  AnmHolder* holder = new (mParent->getScene()->mHeap, 4) AnmHolder(nullptr, nullptr);
  holder->mType = ANM_TYPE_NONE;
  holder->mIdx = idx;
  appendAnm(holder);
}

AnmHolder* AnmDirector::getAnm(u16 idx) { return (AnmHolder*)nw4r::ut::List_GetNth(&mAnms, idx); }

AnmObj* AnmDirector::getAnmObj(u16 idx) {
  return ((AnmHolder*)nw4r::ut::List_GetNth(&mAnms, idx))->mAnmObj;
}

void AnmDirector::addToModel(u16 idx) {
  addToModel(getAnmObj(idx));
  if (mSoundActor) {
    mSoundActor->setupBrasd(getAnm(idx)->mSoundFile);
  }
}

void AnmDirector::addToModel(AnmObj* anmObj) { mModel->SetAnmObj(anmObj); }

void AnmDirector::setActive(AnmType type, AnmHolder* holder) {
  mPrevious[type] = mActive[type];
  mActive[type] = holder;
}

void AnmDirector::restorePrevious(AnmType type) { mPrevious[type] = mActive[type]; }

AnmHolder* AnmDirector::getActive(AnmType type) const { return mActive[type]; }

AnmHolder* AnmDirector::getPrevious(AnmType type) const { return mPrevious[type]; }

bool AnmDirector::hasActive(AnmType type) const { return mActive[type] != nullptr; }

bool AnmDirector::hasPrevious(AnmType type) const { return mPrevious[type] != nullptr; }

AnmObj* AnmDirector::getActiveAnmObj(AnmType type) const { return mActive[type]->mAnmObj; }

void AnmDirector::detach(AnmType type) {
  if (mActive[type]) {
    mActive[type]->mAnmObj->DetachFromParent();
  }
}

inline void AnmDirector::playAlone(u16 idx, f32 frame, f32 updateRate) {
  AnmType type = getAnm(idx)->mType;
  detach(type);
  detachAllFromBlend(type);
  addToModel(idx);
  setActive(type, getAnm(idx));
  mActive[type]->mAnmObj->SetFrame(frame);
  mActive[type]->mAnmObj->SetUpdateRate(updateRate);
  if (type == ANM_TYPE_CHR) {
    mFlags &= ~1;
  }
}

void AnmDirector::play(u16 idx, f32 frame, f32 updateRate) {
  playAlone(idx, frame, updateRate);
}

void AnmDirector::attachToBlendAndPlay(u16 idx, int blendIdx, f32 frame, f32 updateRate) {
  AnmType type = getAnm(idx)->mType;
  mBlends[type]->attach(getAnm(idx), blendIdx);
  setActive(type, getAnm(idx));
  getAnmObj(idx)->SetFrame(frame);
  getAnmObj(idx)->SetUpdateRate(updateRate);
  mFlags |= (u16)(1 << type);
}

void AnmDirector::addBlendToModel(AnmType type) {
  if (mBlends[type]) {
    addToModel(mBlends[type]->mAnmObj);
  }
}

void AnmDirector::playBlend(u16 idx, bool stopPrevious, f32 frame, f32 updateRate) {
  AnmType type = getAnm(idx)->mType;
  if (mActive[type] && idx == mActive[type]->mIdx) {
    return;
  }
  detach(getAnm(idx)->mType);
  mBlends[type]->start(mActive[type], getAnm(idx), stopPrevious);
  setActive(type, getAnm(idx));
  AnmObj* anmObj = getAnmObj(idx);
  anmObj->SetFrame(frame);
  anmObj = getAnmObj(idx);
  anmObj->SetUpdateRate(updateRate);
  addToModel(mBlends[type]->mAnmObj);
  if (mSoundActor) {
    mSoundActor->setupBrasd(getAnm(idx)->mSoundFile);
  }
  mFlags |= (u16)(1 << type);
}

void AnmDirector::stop(AnmType type) {
  detach(type);
  detachAllFromBlend(type);
  setActive(type, nullptr);
  mFlags &= ~(u16)(1 << type);
}

void AnmDirector::update() {
  Audio::LinkedRaceActor* soundActor = mSoundActor;
  if (soundActor && hasActive(ANM_TYPE_CHR)) {
    AnmHolder* holder = getActive(ANM_TYPE_CHR);
    if (holder) {
      soundActor->updateBrasdFrame(holder->getFrame());
    }
  }
  updateBlend();
}

/// The fade is over, so the model goes back to the animation itself.
inline void AnmDirector::endBlend(AnmBlendHolder* blend) {
  AnmType type = blend->mType;
  u16 idx = mActive[type]->mIdx;
  blend->mAnmObj->DetachFromParent();
  addToModel(idx);
  if (type == ANM_TYPE_CHR) {
    mFlags &= ~1;
  }
}

void AnmDirector::updateBlend() {
  AnmBlendHolder* blend = nullptr;
  while ((blend = (AnmBlendHolder*)nw4r::ut::List_GetNext(&mBlendList, blend)) != nullptr) {
    if (blend->update()) {
      endBlend(blend);
    }
  }

  if (mActive[ANM_TYPE_CHR] == nullptr) {
    return;
  }
  if (!mActive[ANM_TYPE_CHR]->isPlayedOnce()) {
    return;
  }
  if (!mActive[ANM_TYPE_CHR]->isDone()) {
    return;
  }
  if (mNextIdx < 0) {
    return;
  }
  playBlend(mNextIdx, false, 0.0f, 1.0f);
  mNextIdx = -1;
}

void AnmDirector::createBlends(bool blend) {
  if (blend && mBlends == nullptr) {
    mBlends = new (mParent->getScene()->mHeap, 4) AnmBlendHolder*[ANM_TYPE_COUNT];
    for (int i = 0; i < ANM_TYPE_COUNT; i++) {
      mBlends[i] = nullptr;
    }
  }
}

void AnmDirector::findModel() {
  if (!(mFlags & 0x400)) {
    mModel = mParent->mCurScnMdl->getScnMdlSimple();
    mFlags |= 0x400;
  }
}

void AnmDirector::setModel(ScnMdlSimple* model) {
  mModel = model;
  for (u16 i = 0; i < ANM_TYPE_COUNT; i++) {
    AnmType type = (AnmType)i;
    if (mActive[i]) {
      if (isBlending(type)) {
        mBlends[type]->mAnmObj->DetachFromParent();
      } else {
        detach(type);
      }
      AnmObj* anmObj = mActive[i]->mAnmObj;
      if (isBlending((AnmType)i)) {
        anmObj = mBlends[type]->mAnmObj;
      }
      mModel->SetAnmObj(anmObj);
    }
  }
}

AnmDirectorAddedChrs::AnmDirectorAddedChrs(ModelDirector* parent, u8 count)
    : AnmDirector(parent), mAddedChrCount(count) {
  mAddedChrs = new (mParent->getScene()->mHeap, 4) AnmHolder*[mAddedChrCount];
  for (u8 i = 0; i < mAddedChrCount; i++) {
    mAddedChrs[i] = nullptr;
  }
}

AnmDirectorAddedChrs::~AnmDirectorAddedChrs() {}

void AnmDirectorAddedChrs::vf08(u16 idx, f32 frame, f32 updateRate) {
  AnmType type = getAnm(idx)->mType;
  addToModel(idx);
  setActive(type, getAnm(idx));
  mActive[type]->mAnmObj->SetFrame(frame);
  mActive[type]->mAnmObj->SetUpdateRate(updateRate);
}

void AnmDirectorAddedChrs::detach(AnmType type) {
  if (mActive[type]) {
    mActive[type]->mAnmObj->DetachFromParent();
  }
  if (type == ANM_TYPE_CHR && mActive[type]) {
    for (u8 i = 0; i < mAddedChrCount; i++) {
      if (mAddedChrs[i]) {
        mAddedChrs[i]->mAnmObj->DetachFromParent();
        mAddedChrs[i] = nullptr;
      }
    }
  }
}

