// Unit 0x00BB7A38-0x00BB7B2C (.text): fn_00BB7A38, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The slots before 0x20 are not known.
struct UnkAllocator {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void* unk20(u32 size, u32 align);
};

// Field names describe their use here only (hypothesis).
struct UnkBlockPool {
    u32 unk00;
    u32* mBuffer;           // 0x04: index list, then the blocks
    u32* mData;             // 0x08: first block, 16-byte aligned
    u32 mSize;              // 0x0C
    u32 mBlockCount;        // 0x10: size / 1 KiB
    u32 unk14;              // 0x14
    u32 mFreeCount;         // 0x18
    u8 mReady;              // 0x1C
    UnkAllocator* mAllocator;  // 0x20

    void init(void* mem, u32 size) {
        if (mBuffer != 0) {
            return;
        }
        mSize = size;
        mBlockCount = size >> 10;
        unk14 = 0;
        mFreeCount = 0;
        mBuffer = (u32*)mem;
        mData = (u32*)(((u32)((u32*)mem + mBlockCount) + 0xF) & ~0xF);
        u32* buffer = mBuffer;
        u32 n = (mSize - ((u32)mData - (u32)mBuffer)) >> 10;
        for (u32 i = 0; i < n; i++) {
            buffer[mFreeCount] = i;
            mFreeCount++;
        }
    }
};

// Allocates the buffer of a pool of 1 KiB blocks and fills its index list.
extern "C" void fn_00BB7A38(UnkBlockPool* self, UnkAllocator* allocator, u32 size) {
    if (self->mBuffer == 0 && allocator != 0) {
        self->init(allocator->unk20(size, 0x10), size);
        if (self->mBuffer != 0) {
            self->mAllocator = allocator;
            self->mReady = 1;
        }
    }
}
