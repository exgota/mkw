// Source:
// https://github.com/zeldaret/ss/blob/main/src/egg/gfx/eggTextureBuffer.cpp

#pragma legacy_struct_alignment on
#include <egg/core/eggTextureBuffer.hpp>

extern "C" GXColor lbl_80386F5C;

namespace EGG {

TextureBuffer* TextureBuffer::spBufferTable[NUM_BUFFERS];
TextureBuffer* TextureBuffer::spHead;
TextureBuffer* TextureBuffer::spTailNotJoin;
u8* TextureBuffer::spBufferAll;
u32 TextureBuffer::sBufferAllSize;

void TextureBuffer::configure() {
  CapTexture::configure();
  mClearColor = lbl_80386F5C;
  mWrapS = 0;
  mWrapT = 0;
  mMinFilter = 1;
  mMagFilter = 1;
  mCapFlags |= 0x10;
}

void TextureBuffer::free() {
  mState = STATE_FREE;

  if (mpPrev != NULL && mpPrev->mState == STATE_FREE) {
    mSize += mpPrev->mSize;
    setBuffer(static_cast<u8*>(getBuffer()) - mpPrev->mSize);

    TextureBuffer* beforeAppend = mpPrev->mpPrev;
    append(mpPrev);

    mpPrev = beforeAppend;
    if (beforeAppend != NULL) {
      beforeAppend->mpNext = this;
    } else {
      spHead = this;
    }
  }

  if (mpNext != NULL && mpNext->mState == STATE_FREE) {
    mSize += mpNext->mSize;

    TextureBuffer* afterAppend = mpNext->mpNext;
    append(mpNext);

    mpNext = afterAppend;
    if (afterAppend != NULL) {
      afterAppend->mpPrev = this;
    }
  }
}

void TextureBuffer::initialize(u32 size, Heap* pHeap) {
  Heap* heap = pHeap == NULL ? Heap::getCurrentHeap() : pHeap;

  sBufferAllSize = size;
  spBufferAll = new (heap, 32) u8[size];

  spTailNotJoin = NULL;
  for (int i = 0; i < NUM_BUFFERS; i++) {
    spBufferTable[i] = new TextureBuffer();
    append(spBufferTable[i]);
  }

  spHead = getNotJoin();
  spHead->mState = STATE_FREE;
  spHead->mSize = size;
  spHead->setBuffer(spBufferAll);
}

TextureBuffer* TextureBuffer::getNotJoin() {
  TextureBuffer* pBuffer = spTailNotJoin;

  spTailNotJoin = spTailNotJoin->mpPrev;
  if (spTailNotJoin != NULL) {
    spTailNotJoin->mpNext = NULL;
  }

  pBuffer->mpPrev = NULL;
  return pBuffer;
}

void TextureBuffer::alloc(u32 size) {
  size += 0x20 - (size & 0x1F);

  for (TextureBuffer* pList = spHead; pList != NULL; pList = pList->mpNext) {
    if (pList->mState == STATE_FREE && pList->mSize >= size) {
      mState = STATE_ALLOCED;
      mSize = size;

      TextureBuffer* oldPrev;
      u8* buffer = static_cast<u8*>(pList->mBuffer);
      setBuffer(buffer);

      mpNext = pList;
      oldPrev = pList->mpPrev;
      mpPrev = oldPrev;

      if (oldPrev != NULL) {
        oldPrev->mpNext = this;
      } else {
        spHead = this;
      }

      pList->mSize -= size;

      if (pList->mSize == 0) {
        if (pList->mpNext != NULL) {
          pList->mpNext->mpPrev = this;
        }
        mpNext = pList->mpNext;
        append(pList);
      } else {
        pList->setBuffer(buffer + size);
        pList->mpPrev = this;
      }

      return;
    }
  }
}

TextureBuffer::~TextureBuffer() {}

} // namespace EGG
