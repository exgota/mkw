// Source:
// https://github.com/doldecomp/ogws/blob/master/include/egg/core/eggStream.h

#pragma once
#include <rk_types.h>
#include <decomp.h>

namespace EGG {

class Stream {
public:
  enum {
    TEXT_BUFFER_SIZE = 0x400,
  };

  enum StreamFlags {
    STREAM_BINARY = 0,
    STREAM_TEXT = 1,
  };

  Stream();
  virtual ~Stream();

  virtual void read(void* data, u32 size) = 0;
  virtual void write(void* data, u32 size) = 0;
  virtual bool eof() const = 0;
  virtual void beginMemoryMap(char*) = 0;
  virtual void endMemoryMap(char*) = 0;
  virtual u32 peek_u32() = 0;

  bool isTextMode() const { return (m_flag & STREAM_TEXT) != 0; }

  u8 read_u8();
  void write_u8(u8);
  s8 read_s8();
  void write_s8(s8);
  u16 read_u16();
  void write_u16(u16);
  s16 read_s16();
  void write_s16(s16);
  u32 read_u32();
  void write_u32(u32);
  s32 read_s32();
  void write_s32(s32);
  u64 read_u64();
  void write_u64(u64);
  f32 read_float();
  void write_float(f32);
  void readString(char* data, int size);
  void writeString(char* data);

  void saferead(void* data, u32 size);
  void safewrite(void* data, u32 size);

  u8 _readByte() {
    u8 data;
    saferead(&data, sizeof(u8));
    return data;
  }

  void copyToTextBuffer();
  char* getNextToken();

  bool isSpace(char);
  bool isCRLF(char c) { return c == '\r' || c == '\n'; }
  bool isUpperSJIS(char);
  char skipSpace();
  void skipUntilCRLF();
  void printf(const char* fmt, ...);

  static char sTextBuffer[TEXT_BUFFER_SIZE];

protected:
  bool mIsTokenReady; // 0x04
  u32 mPosition;      // 0x08
  u16 m_flag;         // 0x0c
  char* mTextBuffer;  // 0x10
  s32 mTextBufferSize;// 0x14
  u32 mGroupIndent;   // 0x18
  bool mAllowComments;// 0x1c
};

class RamStream : public Stream {
public:
  RamStream(u8* data, u32 size);
  virtual ~RamStream() {}

  virtual void read(void* data, u32 size);
  virtual void write(void* data, u32 size);
  virtual bool eof() const;
  virtual void beginMemoryMap(char*);
  virtual void endMemoryMap(char*);
  virtual u32 peek_u32();

private:
  u8* mBuffer;     // 0x20
  u32 mBufferSize; // 0x24
};

} // namespace EGG
