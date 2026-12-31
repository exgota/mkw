// Source:
// https://github.com/doldecomp/ogws/blob/master/src/egg/core/eggStream.cpp

#pragma dont_reuse_strings on
#include <egg/util/eggStream.hpp>
#include <stdio.h>

namespace EGG {

char Stream::sTextBuffer[TEXT_BUFFER_SIZE];

Stream::Stream() : mIsTokenReady(false), m_flag(0) {
  mPosition = 0;
  mGroupIndent = 0;
  mTextBufferSize = sizeof(sTextBuffer);
  mTextBuffer = sTextBuffer;
  mAllowComments = false;
}

Stream::~Stream() {}

u8 Stream::read_u8() {
  if (isTextMode()) {
    int number;
    sscanf(getNextToken(), "%d", &number);
    return static_cast<u8>(number);
  }
  u8 value;
  saferead(&value, sizeof(u8));
  return value;
}

void Stream::write_u8(u8 value) {
  if (isTextMode()) {
    printf("%d ", value);
  } else {
    safewrite(&value, sizeof(u8));
  }
}

s8 Stream::read_s8() {
  if (isTextMode()) {
    int number;
    sscanf(getNextToken(), "%d", &number);
    return static_cast<s8>(number);
  }
  s8 value;
  saferead(&value, sizeof(s8));
  return value;
}

void Stream::write_s8(s8 value) {
  if (isTextMode()) {
    printf("%d ", value);
  } else {
    safewrite(&value, sizeof(s8));
  }
}

u16 Stream::read_u16() {
  if (isTextMode()) {
    int number;
    sscanf(getNextToken(), "%d", &number);
    return static_cast<u16>(number);
  }
  u16 value;
  saferead(&value, sizeof(u16));
  return value;
}

void Stream::write_u16(u16 value) {
  if (isTextMode()) {
    printf("%d ", value);
  } else {
    safewrite(&value, sizeof(u16));
  }
}

s16 Stream::read_s16() {
  if (isTextMode()) {
    int number;
    sscanf(getNextToken(), "%d", &number);
    return static_cast<s16>(number);
  }
  s16 value;
  saferead(&value, sizeof(s16));
  return value;
}

void Stream::write_s16(s16 value) {
  if (isTextMode()) {
    printf("%d ", value);
  } else {
    safewrite(&value, sizeof(s16));
  }
}

u32 Stream::read_u32() {
  u32 value;
  if (isTextMode()) {
    u32 number;
    sscanf(getNextToken(), "%d", &number);
    return number;
  }
  saferead(&value, sizeof(u32));
  return value;
}

void Stream::write_u32(u32 value) {
  if (isTextMode()) {
    printf("%d ", value);
  } else {
    safewrite(&value, sizeof(u32));
  }
}

s32 Stream::read_s32() {
  if (isTextMode()) {
    s32 number;
    sscanf(getNextToken(), "%x", &number);
    return number;
  }
  s32 value;
  saferead(&value, sizeof(s32));
  return value;
}

void Stream::write_s32(s32 value) {
  if (isTextMode()) {
    printf("%x ", value);
  } else {
    safewrite(&value, sizeof(s32));
  }
}

u64 Stream::read_u64() {
  if (isTextMode()) {
    int n;
    sscanf(getNextToken(), "%d", &n);
    printf("%d ", n);
    u64 number;
    sscanf(getNextToken(), "%llu", &number);
    return number;
  }
  u64 value;
  saferead(&value, sizeof(u64));
  return value;
}

void Stream::write_u64(u64 value) {
  if (isTextMode()) {
    printf("%llu ", value);
    int a;
    sscanf(getNextToken(), "%x", &a);
    printf("%04x ", a);
    sscanf(getNextToken(), "%x", &a);
    printf("%08x ", a);
  } else {
    safewrite(&value, sizeof(u64));
  }
}

f32 Stream::read_float() {
  if (isTextMode()) {
    f32 number;
    sscanf(getNextToken(), "%f ", &number);
    return number;
  }
  f32 value;
  saferead(&value, sizeof(f32));
  return value;
}

void Stream::write_float(f32 value) {
  if (isTextMode()) {
    printf("%f ", value);
  } else {
    safewrite(&value, sizeof(f32));
  }
}

void Stream::readString(char* data, int size) {
  if (isTextMode()) {
    snprintf(data, size, "%s", getNextToken());
    return;
  }
  saferead(data, size);
}

void Stream::writeString(char* data) {
  printf("%s", data);
  printf("%d ", 0);
  printf("# %s\r\n", data);
  printf("{\r\n");
  printf("%d ", 0);
  printf("}\r\n");
  printf("%d", 0);
  printf("%d", 0);
}

void Stream::saferead(void* data, u32 size) {
  eof();
  read(data, size);
  mPosition += size;
}

void Stream::safewrite(void* data, u32 size) {
  write(data, size);
  mPosition += size;
  eof();
}

void Stream::skipUntilCRLF() {
  while (!eof()) {
    char ch = _readByte();
    if (isUpperSJIS(ch)) {
      _readByte();
    } else if (ch == '\r' || ch == '\n') {
      return;
    }
  }
}

void Stream::copyToTextBuffer() {
  *mTextBuffer = skipSpace();

  char ch;
  int i = 1;
  while (!eof() && i < mTextBufferSize) {
    ch = _readByte();
    if (isSpace(ch)) {
      mTextBuffer[i] = '\0';
      if (!mAllowComments && ch == '#') {
        skipUntilCRLF();
      }
      return;
    } else {
      mTextBuffer[i++] = ch;
      if (ch == '\0') {
        return;
      }
    }
  }
}

char* Stream::getNextToken() {
  if (!isTextMode()) {
    return nullptr;
  }
  if (mIsTokenReady) {
    mIsTokenReady = false;
    return mTextBuffer;
  }
  copyToTextBuffer();
  return mTextBuffer;
}

bool Stream::isSpace(char c) {
  return c == '\t' || c == '\n' || c == '\r' || c == ' ' ||
         (!mAllowComments && c == '#') || c == '!';
}

bool Stream::isUpperSJIS(char c) {
  u8 byte = static_cast<u8>(c);
  bool ret = false;
  if ((0x81 <= byte && byte <= 0x9F) || (0xE0 <= byte && byte <= 0xFC)) {
    ret = true;
  }
  return ret;
}

char Stream::skipSpace() {
  if (isTextMode()) {
    bool skip = false;
    while (!eof()) {
      char ch = _readByte();
      if (skip) {
        if (isUpperSJIS(ch)) {
          ch = _readByte();
        } else if (isCRLF(ch)) {
          skip = false;
        }
      } else if ((!mAllowComments && ch == '#') || ch == '!') {
        skip = true;
      } else if (!isSpace(ch)) {
        return ch;
      }
    }
  }
  return '\0';
}

RamStream::RamStream(u8* data, u32 size) : mBuffer(data), mBufferSize(size) {}

void RamStream::read(void* data, u32 size) {
  u8* dst = static_cast<u8*>(data);
  for (int i = 0; i < size; i++) {
    dst[i] = mBuffer[mPosition + i];
  }
}

u32 RamStream::peek_u32() {
  u32 val;
  u8* p = reinterpret_cast<u8*>(&val);
  for (int i = 0; i < 4; i++) {
    p[i] = mBuffer[mPosition + i];
  }
  return val;
}

void RamStream::write(void* data, u32 size) {
  u8* src = static_cast<u8*>(data);
  for (int i = 0; i < size; i++) {
    mBuffer[mPosition + i] = src[i];
  }
}

bool RamStream::eof() const {
  return mPosition > mBufferSize;
}

void RamStream::beginMemoryMap(char*) {}

void RamStream::endMemoryMap(char*) {}

} // namespace EGG
