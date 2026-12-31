#pragma once

// The part of nw4r::lyt that the UI code uses, as linked into Mario Kart Wii.
// Class layouts adapted from Pulsar (GameSource/core/nw4r/lyt).
// MIT License, Copyright (c) 2023 MelgMKW

#include <rk_types.h>

#include <nw4r/math/mathTypes.hpp>
#include <nw4r/ut/utColor.hpp>
#include <nw4r/ut/ut_LinkList.hpp>
#include <nw4r/ut/ut_font.hpp>
#include <nw4r/ut/ut_resFont.hpp>

struct ARCHandle;

namespace EGG {
class Allocator;
}

namespace nw4r {
namespace ut {

struct Rect {
  f32 left;
  f32 top;
  f32 right;
  f32 bottom;

  Rect() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
  Rect(f32 l, f32 t, f32 r, f32 b) : left(l), top(t), right(r), bottom(b) {}

  f32 GetWidth() const { return right - left; }
  f32 GetHeight() const { return bottom - top; }
};

namespace detail {

struct RuntimeTypeInfo {
  explicit RuntimeTypeInfo(const RuntimeTypeInfo* parent)
      : mParentTypeInfo(parent) {}

  bool IsDerivedFrom(const RuntimeTypeInfo* info) const {
    for (const RuntimeTypeInfo* it = this; it != nullptr;
         it = it->mParentTypeInfo) {
      if (it == info) {
        return true;
      }
    }
    return false;
  }

  const RuntimeTypeInfo* mParentTypeInfo;
};

template <typename T>
inline const RuntimeTypeInfo* GetTypeInfoFromPtr_(T*) {
  return &T::typeInfo;
}

} // namespace detail

template <typename Derived, typename Base>
inline Derived DynamicCast(Base* ptr) {
  const detail::RuntimeTypeInfo* derivedTypeInfo =
      detail::GetTypeInfoFromPtr_(static_cast<Derived>(nullptr));
  if (ptr) {
    if (ptr->GetRuntimeTypeInfo()->IsDerivedFrom(derivedTypeInfo)) {
      return static_cast<Derived>(ptr);
    }
  }
  return nullptr;
}

template <typename CharType> class TagProcessorBase;

} // namespace ut
} // namespace nw4r

#define NW4R_UT_RTTI_DECL(T)                                                   \
  virtual const nw4r::ut::detail::RuntimeTypeInfo* GetRuntimeTypeInfo()        \
      const {                                                                  \
    return &typeInfo;                                                          \
  }                                                                            \
  static nw4r::ut::detail::RuntimeTypeInfo typeInfo

#define NW4R_UT_RTTI_DEF_BASE(T)                                               \
  nw4r::ut::detail::RuntimeTypeInfo T::typeInfo(nullptr)
#define NW4R_UT_RTTI_DEF_DERIVED(T, BASE)                                      \
  nw4r::ut::detail::RuntimeTypeInfo T::typeInfo(&BASE::typeInfo)

extern "C" void Panic(const char* file, int line, const char* format, ...);

// The file name and line are given because they end up in the binary.
#define NW4R_ASSERT_AT(file, line, expression)                                 \
  ((expression)                                                                \
       ? (void)0                                                               \
       : Panic(file, line, "NW4R:Failed assertion " #expression))

namespace nw4r {
namespace lyt {

class AnimResource;
class AnimTransform;
class DrawInfo;
class Material;
class Pane;
class ResourceAccessor;
class TexMap;

namespace res {
struct AnimationBlock;
struct Group;
struct Material;
struct Pane;
struct Picture;
struct TextBox;
} // namespace res

struct ResBlockSet;

class AnimationLink {
public:
  ut::LinkListNode mLink;
  AnimTransform* mAnimTrans;
  u16 mIdx;
  bool mDisable;
};

class AnimTransform {
public:
  virtual ~AnimTransform();
  virtual void SetResource(const res::AnimationBlock* block,
                           ResourceAccessor* accessor) = 0;
  virtual void SetResource(const res::AnimationBlock* block,
                           ResourceAccessor* accessor, u16 animCount) = 0;
  virtual void Bind(Pane* pane, bool recursive, bool disable = false) = 0;
  virtual void Bind(Material* material, bool disable = false) = 0;
  virtual void Animate(u32 idx, Pane* pane) = 0;
  virtual void Animate(u32 idx, Material* material) = 0;

  u16 GetFrameSize() const;
  bool IsLoopData() const;

  f32 GetFrame() const { return mFrame; }
  void SetFrame(f32 frame) { mFrame = frame; }

  ut::LinkListNode mLink;
  const res::AnimationBlock* mpRes;
  f32 mFrame;
};

class AnimTransformBasic : public AnimTransform {
public:
  AnimTransformBasic();
  virtual ~AnimTransformBasic();
  virtual void SetResource(const res::AnimationBlock* block,
                           ResourceAccessor* accessor);
  virtual void SetResource(const res::AnimationBlock* block,
                           ResourceAccessor* accessor, u16 animCount);
  virtual void Bind(Pane* pane, bool recursive, bool disable = false);
  virtual void Bind(Material* material, bool disable = false);
  virtual void Animate(u32 idx, Pane* pane);
  virtual void Animate(u32 idx, Material* material);

  void** mpFileResAry;
  AnimationLink* mAnimLinkAry;
  u16 mAnimLinkNum;
};
static_assert(sizeof(AnimTransformBasic) == 0x20);

class DrawInfo {
public:
  DrawInfo();
  virtual ~DrawInfo();

  math::MTX34 mViewMtx;
  ut::Rect mViewRect;
  math::VEC2 mLocationAdjustScale;
  f32 mGlobalAlpha;
  struct {
    u8 mulViewDraw : 1;
    u8 influencedAlpha : 1;
    u8 locationAdjust : 1;
    u8 invisiblePaneCalculateMtx : 1;
  } mFlag;
};
static_assert(sizeof(DrawInfo) == 0x54);

namespace detail {
class PaneBase {
public:
  PaneBase();
  virtual ~PaneBase();
  ut::LinkListNode mLink;
};
} // namespace detail

struct Size {
  f32 width;
  f32 height;
};

typedef ut::LinkList<Pane, offsetof(detail::PaneBase, mLink)> PaneList;
typedef ut::LinkList<AnimationLink, offsetof(AnimationLink, mLink)>
    AnimationLinkList;

class Pane : public detail::PaneBase {
public:
  explicit Pane(const res::Pane* res);
  virtual ~Pane();
  NW4R_UT_RTTI_DECL(Pane);                                        // 0x0c
  virtual void CalculateMtx(const DrawInfo& info);                // 0x10
  virtual void Draw(const DrawInfo& info);                        // 0x14
  virtual void DrawSelf(const DrawInfo& info);                    // 0x18
  virtual void Animate(u32 option);                               // 0x1c
  virtual void AnimateSelf(u32 option);                           // 0x20
  virtual ut::Color GetVtxColor(u32 idx) const;                   // 0x24
  virtual void SetVtxColor(u32 idx, ut::Color color);             // 0x28
  virtual u8 GetColorElement(u32 idx) const;                      // 0x2c
  virtual void SetColorElement(u32 idx, u8 value);                // 0x30
  virtual u8 GetVtxColorElement(u32 idx) const;                   // 0x34
  virtual void SetVtxColorElement(u32 idx, u8 value);             // 0x38
  virtual Pane* FindPaneByName(const char* name, bool recursive); // 0x3c
  virtual Material* FindMaterialByName(const char* name,
                                       bool recursive);           // 0x40
  virtual void BindAnimation(AnimTransform* anim, bool recursive,
                             bool disable);                       // 0x44
  virtual void UnbindAnimation(AnimTransform* anim, bool recursive); // 0x48
  virtual void UnbindAllAnimation(bool recursive);                // 0x4c
  virtual void UnbindAnimationSelf(AnimTransform* anim);          // 0x50
  virtual AnimationLink* FindAnimationLinkSelf(AnimTransform* anim); // 0x54
  virtual AnimationLink*
  FindAnimationLinkSelf(const AnimResource& anim);                // 0x58
  virtual void SetAnimationEnable(AnimTransform* anim, bool enable,
                                  bool recursive);                // 0x5c
  virtual void SetAnimationEnable(const AnimResource& anim, bool enable,
                                  bool recursive);                // 0x60
  virtual u32 GetMaterialNum() const;                             // 0x64
  virtual Material* GetMaterial() const;                          // 0x68
  virtual Material* GetMaterial(u32 idx) const;                   // 0x6c
  virtual void LoadMtx(const DrawInfo& info);                     // 0x70

  void AppendChild(Pane* child);
  void AddAnimationLink(AnimationLink* link);
  const ut::Rect GetPaneRect(const DrawInfo& info) const;
  math::VEC2 GetVtxPos() const;

  Pane* GetParent() const { return mParent; }
  PaneList& GetChildList() { return mChildList; }
  const char* GetName() const { return mName; }
  const char* GetUserData() const { return mUserData; }
  bool IsVisible() const { return (mFlag & 1) != 0; }
  void SetVisible(BOOL visible) { mFlag = (mFlag & 0xfe) | visible; }

  void SetInfluencedAlpha(bool influenced) {
    mFlag = (u8)((mFlag & 0xFD) | (influenced ? 2 : 0));
  }
  void SetTranslate(const math::VEC3& translate) {
    mTranslate.x = translate.x;
    mTranslate.y = translate.y;
    mTranslate.z = translate.z;
  }
  void SetTranslate(const math::VEC2& translate) {
    mTranslate = math::VEC3(translate.x, translate.y, 0.0f);
  }
  void SetRotate(const math::VEC3& rotate) { mRotate = rotate; }
  void SetScale(const math::VEC2& scale) {
    mScale.x = scale.x;
    mScale.y = scale.y;
  }
  void SetAlpha(u8 alpha) { mAlpha = alpha; }
  const math::MTX34& GetGlobalMtx() const { return mGlbMtx; }
  void SetGlobalMtx(const math::MTX34& mtx) { mGlbMtx = mtx; }
  u8 GetGlobalAlpha() const { return mGlbAlpha; }
  void SetGlobalAlpha(u8 alpha) { mGlbAlpha = alpha; }

  Pane* mParent;                 // 0x0c
  PaneList mChildList;           // 0x10
  AnimationLinkList mAnimList;   // 0x1c
  Material* mMaterial;           // 0x28
  math::VEC3 mTranslate;         // 0x2c
  math::VEC3 mRotate;            // 0x38
  math::VEC2 mScale;             // 0x44
  Size mSize;                    // 0x4c
  math::MTX34 mMtx;              // 0x54
  math::MTX34 mGlbMtx;           // 0x84
  const DrawInfo* mEffectiveDrawInfo; // 0xb4
  u8 mAlpha;                     // 0xb8
  u8 mGlbAlpha;                  // 0xb9
  u8 mBasePosition;              // 0xba
  u8 mFlag;                      // 0xbb
  char mName[0x11];              // 0xbc
  char mUserData[9];             // 0xcd
  bool mUserAllocated;           // 0xd6
};
static_assert(sizeof(Pane) == 0xd8);

namespace detail {
class TexCoordAry {
public:
  TexCoordAry();
  void Free();
  void Reserve(u8 count);
  void SetSize(u8 count);
  void Copy(const void* source, u8 count);

  u8 mCap;
  u8 mNum;
  void* mData;
};
} // namespace detail

class Picture : public Pane {
public:
  virtual ~Picture();
  NW4R_UT_RTTI_DECL(Picture);
  virtual void DrawSelf(const DrawInfo& info);
  virtual ut::Color GetVtxColor(u32 idx) const;
  virtual void SetVtxColor(u32 idx, ut::Color color);
  virtual u8 GetVtxColorElement(u32 idx) const;
  virtual void SetVtxColorElement(u32 idx, u8 value);
  virtual void Append(const TexMap& texMap); // 0x74

  u32 mVtxColors[4];
  detail::TexCoordAry mTexCoordAry;
};
static_assert(sizeof(Picture) == 0xf0);

// A pane without a picture, used as the touch area of a control.
class Bounding : public Pane {
public:
  virtual ~Bounding();
  NW4R_UT_RTTI_DECL(Bounding);
  virtual void DrawSelf(const DrawInfo& info);
};

class TextBox : public Pane {
public:
  virtual ~TextBox();
  NW4R_UT_RTTI_DECL(TextBox);
  virtual void DrawSelf(const DrawInfo& info);
  virtual ut::Color GetVtxColor(u32 idx) const;
  virtual void SetVtxColor(u32 idx, ut::Color color);
  virtual u8 GetVtxColorElement(u32 idx) const;
  virtual void SetVtxColorElement(u32 idx, u8 value);
  virtual void LoadMtx(const DrawInfo& info);
  virtual void AllocStringBuffer(u16 size);                          // 0x74
  virtual void FreeStringBuffer();                                   // 0x78
  virtual u16 SetString(const wchar_t* string, u16 dstIdx = 0);      // 0x7c
  virtual u16 SetString(const wchar_t* string, u16 dstIdx, u16 len); // 0x80

  wchar_t* mTextBuf;                       // 0xd8
  u32 mTextColors[2];                      // 0xdc
  const ut::Font* mpFont;                  // 0xe4
  Size mFontSize;                          // 0xe8
  f32 mLineSpace;                          // 0xf0
  f32 mCharSpace;                          // 0xf4
  ut::TagProcessorBase<wchar_t>* mpTagProcessor; // 0xf8
  u16 mTextBufBytes;                       // 0xfc
  u16 mTextLen;                            // 0xfe
  u8 mTextPosition;                        // 0x100
  struct {
    u8 allocFont : 1;
    u8 textAlignment : 2;
  } mBits;
};
static_assert(sizeof(TextBox) == 0x104);

namespace detail {
struct PaneLink {
  ut::LinkListNode mLink;
  Pane* mTarget;
};
} // namespace detail

typedef ut::LinkList<detail::PaneLink, offsetof(detail::PaneLink, mLink)>
    PaneLinkList;

class Group {
public:
  Group();
  Group(const res::Group* res, Pane* rootPane);
  virtual ~Group();
  void AppendPane(Pane* pane);

  PaneLinkList& GetPaneList() { return mPaneLinkList; }
  const char* GetName() const { return mName; }

  ut::LinkListNode mLink;     // 0x04
  PaneLinkList mPaneLinkList; // 0x0c
  char mName[0x11];           // 0x18
  bool mUserAllocated;        // 0x29
};
static_assert(sizeof(Group) == 0x2c);

class GroupContainer {
public:
  GroupContainer() {}
  ~GroupContainer();
  void AppendGroup(Group* group);
  Group* FindGroupByName(const char* name);

  ut::LinkList<Group, offsetof(Group, mLink)> mGroupList;
};

class TexMap {
public:
  TexMap() {}
  explicit TexMap(const GXTexObj& texObj) {
    Set(texObj);
    SetPalette(nullptr);
  }
  void ReplaceImage(void* palette, u32 id = 0);
  void Set(const GXTexObj& texObj);
  // Drops the palette and the wrap mode, for textures that are not indexed
  void SetPalette(void* palette) {
    mpPalette = palette;
    mBits &= ~0x6000;
    mPaletteEntryNum = 0;
  }

  void* mpImage;
  void* mpPalette;
  u16 mWidth;
  u16 mHeight;
  f32 mMinLOD;
  f32 mMaxLOD;
  u16 mLODBias;
  u16 mPaletteEntryNum;
  u32 mBits;
};
static_assert(sizeof(TexMap) == 0x1c);

struct AlphaCompare {
  u8 comp;
  u8 op;
  u8 ref0;
  u8 ref1;
};

class Material {
public:
  virtual ~Material();
  virtual bool SetupGX(bool modVtxColor, u8 alpha);
  virtual void BindAnimation(AnimTransform* anim);
  virtual void UnbindAnimation(AnimTransform* anim);
  virtual void UnbindAllAnimation();
  virtual void Animate();
  virtual AnimationLink* FindAnimationLink(AnimTransform* anim);
  virtual AnimationLink* FindAnimationLink(const AnimResource& anim);
  virtual void SetAnimationEnable(AnimTransform* anim, bool enable);
  virtual void SetAnimationEnable(const AnimResource& anim, bool enable);

  TexMap* GetTexMapAry();
  const TexMap* GetTexMapAry() const;

  const TexMap& GetTexMap(u8 texMapIdx) const {
    NW4R_ASSERT_AT("material.h", 0x79, texMapIdx < mGXMemNum.texMap);
    return GetTexMapAry()[texMapIdx];
  }
  void SetTexMap(u8 texMapIdx, const TexMap& texMap) {
    NW4R_ASSERT_AT("material.h", 0x88, texMapIdx < mGXMemNum.texMap);
    GetTexMapAry()[texMapIdx] = texMap;
  }
  u8 GetTextureNum() const { return mGXMemNum.texMap; }

  const AlphaCompare* GetAlphaComparePtr() const;
  AlphaCompare* GetAlphaComparePtr();
  bool IsAlphaCompareCap() const { return mGXMemCap.alpComp; }
  const AlphaCompare& GetAlphaCompare() const {
    NW4R_ASSERT_AT("material.h", 0xfc, IsAlphaCompareCap());
    return *GetAlphaComparePtr();
  }
  void SetAlphaCompare(const AlphaCompare& alphaCompare) {
    NW4R_ASSERT_AT("material.h", 0x102, IsAlphaCompareCap());
    *GetAlphaComparePtr() = alphaCompare;
  }

  struct BitGXNums {
    u32 texMap : 4;
    u32 texSRT : 4;
    u32 texCoordGen : 4;
    u32 indSRT : 2;
    u32 indStage : 3;
    u32 tevSwap : 1;
    u32 tevStage : 5;
    u32 chanCtrl : 1;
    u32 matCol : 1;
    u32 alpComp : 1;
    u32 blendMode : 1;
  };

  GXColorS10 GetTevColor(u32 idx) const { return mTevCols[idx]; }
  void SetTevColor(u32 idx, const GXColorS10& color) { mTevCols[idx] = color; }

  AnimationLinkList mAnimList; // 0x04
  GXColorS10 mTevCols[3];      // 0x10
  u32 mTevKCols[4];            // 0x28
  BitGXNums mGXMemCap;         // 0x38
  BitGXNums mGXMemNum;         // 0x3c
  void* mpGXMem;               // 0x40
  char mName[0x15];            // 0x44
  bool mUserAllocated;         // 0x59
};
static_assert(sizeof(Material) == 0x5c);

class ResourceAccessor {
public:
  ResourceAccessor();
  virtual ~ResourceAccessor();
  virtual void* GetResource(u32 type, const char* name, u32* size = 0) = 0;
  virtual ut::Font* GetFont(const char* name);
};

class FontRefLink {
public:
  FontRefLink();
  void Set(const char* fontName, ut::Font* font);

  ut::LinkListNode mLink;
  char mFontName[0x80];
  ut::Font* mpFont;
};
static_assert(sizeof(FontRefLink) == 0x8c);

class ArcResourceLink {
public:
  void Set(void* archive, const char* resRootDirectory);

  ut::LinkListNode mLink; // 0x00
  u8 mHandle[0x1c];       // 0x08, ARCHandle
  void* mpArcBuf;
  char mResRootDir[0x80];
};
static_assert(sizeof(ArcResourceLink) == 0xa8 - 4 + 4);

class MultiArcResourceAccessor : public ResourceAccessor {
public:
  MultiArcResourceAccessor();
  virtual ~MultiArcResourceAccessor();
  virtual void* GetResource(u32 type, const char* name, u32* size = 0);
  virtual ut::Font* GetFont(const char* name);
  void Attach(ArcResourceLink* link);
  void AttachFont(FontRefLink* link);

  ut::LinkList<ArcResourceLink, 0> mArcList;
  ut::LinkList<FontRefLink, 0> mFontList;
};
static_assert(sizeof(MultiArcResourceAccessor) == 0x1c);

class Layout {
public:
  Layout();
  virtual ~Layout();                                                 // 0x08
  virtual bool Build(const void* buffer, ResourceAccessor* accessor); // 0x0c
  virtual AnimTransform* CreateAnimTransform();                      // 0x10
  virtual AnimTransform* CreateAnimTransform(const void* buffer,
                                             ResourceAccessor* accessor);
  virtual AnimTransform* CreateAnimTransform(const AnimResource& res,
                                             ResourceAccessor* accessor);
  virtual void BindAnimation(AnimTransform* anim);                   // 0x1c
  virtual void UnbindAnimation(AnimTransform* anim);                 // 0x20
  virtual void UnbindAllAnimation();                                 // 0x24
  virtual bool BindAnimationAuto(const AnimResource& res,
                                 ResourceAccessor* accessor);        // 0x28
  virtual void SetAnimationEnable(AnimTransform* anim, bool enable); // 0x2c
  virtual void CalculateMtx(const DrawInfo& info);                   // 0x30
  virtual void Draw(const DrawInfo& info);                           // 0x34
  virtual void Animate(u32 option = 0);                              // 0x38
  virtual void
  SetTagProcessor(ut::TagProcessorBase<wchar_t>* tagProcessor);      // 0x3c

  static MEMAllocator* mspAllocator;

  Pane* GetRootPane() const { return mpRootPane; }
  GroupContainer* GetGroupContainer() const { return mpGroupContainer; }

  ut::LinkList<AnimTransform, offsetof(AnimTransform, mLink)> mAnimTransList;
  Pane* mpRootPane;                 // 0x10
  GroupContainer* mpGroupContainer; // 0x14
  Size mLayoutSize;                 // 0x18
};
static_assert(sizeof(Layout) == 0x20);

} // namespace lyt
} // namespace nw4r

// Class names and layouts informed by mkw-sp (MIT, Copyright 2021-2023 Pablo
// Stebler).
