#include "types.h"

// The slots before 0x38 are not known.
struct UnkStream {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual s32 unk38(void* data, u32 size);
};

struct Unk00140050 {
    u8 unk00[0x24];
    u8* mBuffer;  // 0x24
    u32 mSize;    // 0x28
    u32 mPos;     // 0x2C
};

// Passes the next 0x40 bytes of the buffer to the stream.
extern "C" void fn_00140050(Unk00140050* self, UnkStream* stream) {
    if (self->mPos + 0x40 <= self->mSize) {
        if (stream->unk38(self->mBuffer + self->mPos, 0x40) > 0) {
            self->mPos += 0x40;
        }
    }
}
