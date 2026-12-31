// Source:
// https://github.com/zeldaret/ss/blob/main/include/egg/gfx/eggTextureBuffer.h

#pragma once

#include <rk_types.h>
#include <egg/core/eggHeap.hpp>
#include <egg/gfx/eggTexture.hpp>

namespace EGG {

class TextureBuffer : public CapTexture {
public:
  enum EBufferState {
    STATE_FREE = 0,
    STATE_ALLOCED = 1,
  };

  TextureBuffer() : mSize(0), mState(STATE_FREE), mpNext(NULL), mpPrev(NULL) {}
  virtual ~TextureBuffer();
  virtual void configure();

  void free();
  static void initialize(u32 size, Heap* pHeap);
  static TextureBuffer* getNotJoin();
  void alloc(u32 size);

  static TextureBuffer* alloc(u16 width, u16 height, GXTexFmt format) {
    if (width == 0 || height == 0) {
      return NULL;
    }
    TextureBuffer* buffer = getNotJoin();
    buffer->mWidth = width;
    buffer->mHeight = height;
    buffer->mFormat = format;
    buffer->configure();
    buffer->alloc(buffer->getBufferSize());
    return buffer;
  }

  static void append(TextureBuffer* pBuf) {
    if (spTailNotJoin != NULL) {
      spTailNotJoin->mpNext = pBuf;
    }
    pBuf->mpPrev = spTailNotJoin;
    pBuf->mpNext = NULL;
    spTailNotJoin = pBuf;
  }

  static const int NUM_BUFFERS = 128;

  static TextureBuffer* spHead;
  static TextureBuffer* spTailNotJoin;
  static u8* spBufferAll;
  static u32 sBufferAllSize;
  static TextureBuffer* spBufferTable[NUM_BUFFERS];

private:
  u32 mSize;             // 0x28
  EBufferState mState;   // 0x2C
  TextureBuffer* mpNext; // 0x30
  TextureBuffer* mpPrev; // 0x34
};

} // namespace EGG
