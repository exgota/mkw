typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

namespace {

struct BinHeader {
    char magic0, magic1, magic2, magic3;
    u32 size;
    u8 version;
    u8 p0, p1, p2, p3, p4, p5, p6;
};

struct BinData {
    u16 f00;
    u8 b00, b01, b02, b03, b04, b05, b06, b07;
    u8 b08, b09, b0A, b0B, b0C, b0D, b0E, b0F;
    u8 b10, b11, b12, b13, b14, b15, b16, b17;
    u8 b18, b19, b1A, b1B, b1C, b1D, b1E, b1F;
    u8 b20, b21, b22, b23, b24, b25;
    u32 f28;
    u32 f2C;
    u32 f30;
};

struct Bin {
    BinHeader header;
    BinData data;
};

struct IBinary {
    virtual void SetBinaryInner(const Bin&);
    virtual void GetBinaryInner(Bin*) const;
    virtual const char* GetBinaryType() const;
    virtual u32 GetBinarySize() const;
    virtual u8 GetVersion() const;
};

} // namespace

extern "C" void fn_8022F3F8(const IBinary* self, void* bin) {
    Bin* pBin = (Bin*)bin;
    BinHeader hdr = {0};
    pBin->header = hdr;
    pBin->header.version = self->GetVersion();
    pBin->header.size = self->GetBinarySize();
    for (int i = 0; i < 4; i++) {
        (&pBin->header.magic0)[i] = self->GetBinaryType()[i];
    }
    BinData data = {0};
    pBin->data = data;
    self->GetBinaryInner(pBin);
}
