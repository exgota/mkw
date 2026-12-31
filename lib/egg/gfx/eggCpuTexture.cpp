#pragma explicit_zero_data on
extern "C" {
void beginFrame__Q23EGG14CoreControllerFP9PADStatus();
void endFrame__Q23EGG14CoreControllerFv();
void setAccParam__Q23EGG14CoreControllerFff();
void setDistParam__Q23EGG14CoreControllerFff();
void setHoriParam__Q23EGG14CoreControllerFff();
void setPosParam__Q23EGG14CoreControllerFff();
void* lbl_802A2AF0[8] __attribute__((aligned(8))) = {0, 0, (void*)setPosParam__Q23EGG14CoreControllerFff, (void*)setHoriParam__Q23EGG14CoreControllerFff, (void*)setDistParam__Q23EGG14CoreControllerFff, (void*)setAccParam__Q23EGG14CoreControllerFff, (void*)beginFrame__Q23EGG14CoreControllerFP9PADStatus, (void*)endFrame__Q23EGG14CoreControllerFv};
}
#pragma explicit_zero_data reset

#pragma legacy_struct_alignment on
#include <egg/core/eggHeap.hpp>
#include <egg/math/eggVector.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxTexFmt.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/os/osCache.h>

extern "C" {
u16 GXGetTexObjWidth(const GXTexObj* obj);
u16 GXGetTexObjHeight(const GXTexObj* obj);
GXTexFmt GXGetTexObjFmt(const GXTexObj* obj);
int GXGetTexObjWrapS(const GXTexObj* obj);
int GXGetTexObjWrapT(const GXTexObj* obj);
int GXGetTexObjMinFilt(const GXTexObj* obj);
int GXGetTexObjMagFilt(const GXTexObj* obj);
void* GXGetTexObjData(const GXTexObj* obj);
f32 FrSqrt(f32 x);
void VecToRgb(GXColor& out, const EGG::Vector3f& n);
extern void* __vt__Q23EGG10CpuTexture[];
}

namespace EGG {

static inline f32 FSqrt_(f32 x) {
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

static inline u32 getI8Off(u16 x, u16 y, u16 w) {
  int o = (x & 7) + (y & 3) * 8;
  return o + ((x >> 3) + (y >> 2) * (w / 8)) * 32;
}

struct ResTIMG {
  u8 format;         // 0x00
  u8 alphaEnabled;   // 0x01
  u16 width;         // 0x02
  u16 height;        // 0x04
  u8 wrapS;          // 0x06
  u8 wrapT;          // 0x07
  u8 indexTexture;   // 0x08
  u8 colorFormat;    // 0x09
  u16 numColors;     // 0x0A
  u32 paletteOffset; // 0x0C
  u8 mipmapEnabled;  // 0x10
  u8 doEdgeLOD;      // 0x11
  u8 biasClamp;      // 0x12
  u8 maxAnisotropy;  // 0x13
  u8 minFilter;      // 0x14
  u8 magFilter;      // 0x15
  s8 minLOD;         // 0x16
  s8 maxLOD;         // 0x17
  u8 mipmapCount;    // 0x18
  u8 _19;            // 0x19
  s16 LODBias;       // 0x1A
  s32 imageOffset;   // 0x1C
};

namespace {

static inline void blendColor(GXColor& outColor, const GXColor& c1, const GXColor& c2, f32 amount) {
  if (amount <= 0.0f) {
    outColor = c1;
  } else if (amount >= 1.0f) {
    outColor = c2;
  } else {
    outColor.r = c1.r + amount * (c2.r - c1.r);
    outColor.g = c1.g + amount * (c2.g - c1.g);
    outColor.b = c1.b + amount * (c2.b - c1.b);
    outColor.a = c1.a + amount * (c2.a - c1.a);
  }
}

static void makeGradient(int op, GXColor* outColor, u16 size, u16 start, u16 end, const GXColor& c1, const GXColor& c2) {
  // Match retail .sdata2 literal order (from stripped blendColor before makeGradient).
  (void)0.0f;
  (void)1.0f;
  (void)4503599627370496.0;
  for (int i = 0; i < start + 1; i++) {
    outColor[i] = c1;
  }
  for (int i = end - 1; i < size; i++) {
    outColor[i] = c2;
  }
  for (int i = start + 1; i < end - 1; i++) {
    f32 ratio = (f32)(i - start) / (f32)(end - start);
    switch (op) {
    case 0:
      break;
    case 1:
      ratio *= ratio;
      break;
    case 2:
      ratio *= ratio;
      ratio *= ratio;
      break;
    case 3:
      ratio *= ratio;
      ratio *= ratio;
      ratio *= ratio;
      break;
    case 4:
      ratio *= ratio;
      ratio *= ratio;
      ratio *= ratio;
      ratio *= ratio;
      break;
    case 5: {
      f32 m = ratio - 1.0f;
      ratio = -m * m + 1.0f;
      break;
    }
    case 6: {
      f32 m = ratio - 1.0f;
      ratio = -m * m * m * m + 1.0f;
      break;
    }
    default:
      break;
    }
    blendColor(outColor[i], c1, c2, ratio);
  }
}

} // namespace

class CpuTexture {
public:
  enum {
    CONFIGURED = 1,
    HAS_HEADER = 2,
    NEEDS_BUFFER_FREE = 4,
  };

  u16 mWidth;    // 0x00
  u16 mHeight;   // 0x02
  u8 mFlags;     // 0x04
  u8 mFormat;    // 0x05
  u8 mWrapS;     // 0x06
  u8 mWrapT;     // 0x07
  u8 mMinFilter; // 0x08
  u8 mMagFilter; // 0x09
  void* mBuffer; // 0x0c

  CpuTexture();
  CpuTexture(u16 width, u16 height, GXTexFmt format);
  virtual ~CpuTexture();
  virtual void configure();
  virtual void getTexObj(GXTexObj* obj) const;

  void flush() const;
  void buildHeader() const;
  void fillNormalMapSphere();
  void fillGradient(int op, int unk, u16 start, u16 end, const GXColor& c1, const GXColor& c2, bool b1, bool b2);
  void alloc(Heap* heap);
  void allocWithHeaderDebug(Heap* heap);
  void allocate(Heap* heap);
  void setColor(u16 x, u16 y, GXColor color);

  void setBuffer(void* buf) {
    mBuffer = buf;
    mFlags &= ~HAS_HEADER;
  }

  ResTIMG* getHeader() const { return reinterpret_cast<ResTIMG*>(static_cast<u8*>(mBuffer) - sizeof(ResTIMG)); }
  u32 getBufferSize() const { return GXGetTexBufferSize(mWidth, mHeight, (GXTexFmt)mFormat, false, 1); }
};

CpuTexture::CpuTexture() {
  mWidth = 0;
  mHeight = 0;
  mFormat = 6;
  mWrapS = 0;
  mWrapT = 0;
  mMinFilter = 1;
  mMagFilter = 1;
  mBuffer = nullptr;
}

CpuTexture::CpuTexture(u16 width, u16 height, GXTexFmt format) {
  mWidth = width;
  mHeight = height;
  mFormat = format;
  mWrapS = 0;
  mWrapT = 0;
  mMinFilter = 1;
  mMagFilter = 1;
  mBuffer = nullptr;
}

extern "C" CpuTexture* CpuTexture_construct(CpuTexture* self, const GXTexObj* obj) {
  reinterpret_cast<void**>(self)[4] = __vt__Q23EGG10CpuTexture;
  self->mWidth = GXGetTexObjWidth(obj);
  self->mHeight = GXGetTexObjHeight(obj);
  self->mFormat = GXGetTexObjFmt(obj);
  self->mWrapS = GXGetTexObjWrapS(obj);
  self->mWrapT = GXGetTexObjWrapT(obj);
  self->mMinFilter = GXGetTexObjMinFilt(obj);
  self->mMagFilter = GXGetTexObjMagFilt(obj);
  self->mBuffer = static_cast<char*>(GXGetTexObjData(obj)) + 0x80000000;
  return self;
}

CpuTexture::~CpuTexture() {
  if ((mFlags & NEEDS_BUFFER_FREE) != 0) {
    delete[] static_cast<char*>(mBuffer);
  }
}

void CpuTexture::getTexObj(GXTexObj* obj) const {
  GXInitTexObj(obj, mBuffer, mWidth, mHeight, (GXTexFmt)mFormat, mWrapS, mWrapT, 0);
  GXInitTexObjLOD(obj, mMinFilter, mMagFilter, 0.0f, 0.0f, 0.0f, false, false, 0);
}

extern "C" void CpuTexture_invalidate(const CpuTexture* self) {
  DCInvalidateRange(self->mBuffer, self->getBufferSize());
}

void CpuTexture::flush() const {
  DCFlushRange(mBuffer, getBufferSize());
}

void CpuTexture::buildHeader() const {
  ResTIMG* hdr = getHeader();
  hdr->format = mFormat;
  hdr->alphaEnabled = 1;
  hdr->width = mWidth;
  hdr->height = mHeight;
  hdr->wrapS = mWrapS;
  hdr->wrapT = mWrapT;
  hdr->indexTexture = 0;
  hdr->colorFormat = 0;
  hdr->numColors = 0;
  hdr->paletteOffset = 0;
  hdr->mipmapEnabled = 0;
  hdr->doEdgeLOD = 0;
  hdr->biasClamp = 0;
  hdr->maxAnisotropy = 0;
  hdr->minFilter = mMinFilter;
  hdr->magFilter = mMagFilter;
  hdr->minLOD = 0;
  hdr->maxLOD = 0;
  hdr->mipmapCount = 1;
  hdr->LODBias = 0;
  hdr->imageOffset = sizeof(ResTIMG);
}

#pragma legacy_struct_alignment off
void CpuTexture::fillNormalMapSphere() {
  int width = mWidth;
  int height = mHeight;
  f32 scale = 1.0f;
  f32 radius = scale * width / 2.0f;
  for (u16 y = 0; y < height; y++) {
    for (u16 x = 0; x < width; x++) {
      struct {
        f32 x, y, z;
      } vec;
      int cx = x - (width / 2);
      int cy = (height / 2) - y;
      vec.x = cx;
      vec.y = cy;
      f32 sq = vec.x * vec.x + vec.y * vec.y;
      if (sq > radius * radius) {
        sq = radius * radius;
      }
      vec.z = FSqrt_(radius * radius - sq);
      GXColor color;
      PSVECNormalize((const EGG::Vector3f&)vec, (EGG::Vector3f&)vec);
      VecToRgb(color, (const EGG::Vector3f&)vec);
      color.r = color.a;
      setColor(x, y, color);
    }
  }
  flush();
}

#pragma legacy_struct_alignment on
void CpuTexture::fillGradient(int op, int unk, u16 start, u16 end, const GXColor& c1, const GXColor& c2, bool b1, bool b2) {
  GXColor gradient[1024];
  GXColor colors[256];
  bool swapMode = unk == 's' || unk == 'S';
  u16 width = swapMode ? mWidth : mHeight;
  u16 height = swapMode ? mHeight : mWidth;
  u16 mid = width / 2;

  makeGradient(op, gradient, width, start, end, c1, c2);
  if (b1) {
    for (int i = 0; i < width; i++) {
      colors[i] = gradient[i < mid ? i + mid : i - mid];
    }
    for (int i = 0; i < width; i++) {
      gradient[i] = colors[i];
    }
  }

  u16 start2 = b2 ? 0 : start;
  u16 end2 = b2 ? width : end;
  for (u16 x = start2; x < end2; x++) {
    for (u16 y = 0; y < height; y++) {
      if (swapMode) {
        setColor(x, y, gradient[x]);
      } else {
        setColor(y, x, gradient[x]);
      }
    }
  }
  flush();
}

void CpuTexture::alloc(Heap* heap) {
  Heap* h = heap == nullptr ? Heap::getCurrentHeap() : heap;
  u32 size = getBufferSize();
  void* buf = new (h, 0x20) char[size];
  setBuffer(buf);
  mFlags |= NEEDS_BUFFER_FREE;
}

void CpuTexture::allocWithHeaderDebug(Heap* heap) {
  Heap* h = heap == nullptr ? Heap::getCurrentHeap() : heap;
  u32 size = getBufferSize();
  char* buf = new (h, 0x20) char[size + sizeof(ResTIMG)];
  void* img = buf + sizeof(ResTIMG);
  setBuffer(img);
  mFlags |= HAS_HEADER;
  mFlags |= NEEDS_BUFFER_FREE;
  buildHeader();
}

void CpuTexture::allocate(Heap* heap) {
  Heap* h = heap == nullptr ? Heap::getCurrentHeap() : heap;
  u32 size = getBufferSize();
  void* buf = new (h, 0x20) char[size];
  setBuffer(buf);
  mFlags |= NEEDS_BUFFER_FREE;
}

void CpuTexture::setColor(u16 x, u16 y, GXColor color) {
  switch (mFormat) {
  case 6:
  case 22: {
    int pix = (x & 3) * 2 + (y & 3) * 8;
    int block = (x >> 2) + (y >> 2) * (mWidth / 4);
    int offset = block * 0x40 + pix;
    u8* dat = static_cast<u8*>(mBuffer) + offset;
    dat[0] = color.a;
    dat[1] = color.r;
    dat[0x20] = color.g;
    dat[0x21] = color.b;
    break;
  }
  case 1:
  case 17: {
    static_cast<u8*>(mBuffer)[getI8Off(x, y, mWidth)] = color.r;
    break;
  }
  }
}

void CpuTexture::configure() {
  mFlags = CONFIGURED;
}

} // namespace EGG
