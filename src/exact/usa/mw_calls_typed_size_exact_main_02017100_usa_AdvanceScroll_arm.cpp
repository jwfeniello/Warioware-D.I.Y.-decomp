/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceScroll main_02017100_usa_AdvanceScroll
#define ResetScrollState target_02017330
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" void ResetScrollState(u8 *self);
extern "C" u8 target_020c94f4[];

#define REG(off) (*(s32 *)(target_020c94f4 + (off)))

extern "C" void AdvanceScroll(u8 *self, s32 steps) {
    if (self[0x50] == 0 && self[0x51] != 0 && *(u32 *)(self + 0x44) != 0) {
        *(u32 *)(self + 0x40) = *(u32 *)(self + 0x44);
        ResetScrollState(self);
        self[0x50] = 1;
    }
    s32 pos = (*(s32 *)(self + 0x30) + *(s32 *)(self + 0x3c) * steps) & 0x1fffff;
    *(s32 *)(self + 0x30) = pos;
    u32 flags = *(u32 *)self;
    switch (flags & 0x30) {
    case 0x10:
        if ((flags & 0xc) != 4)
            return;
        switch (flags & 3) {
        case 0: REG(0xb4) = *(s32 *)(self + 0x30) / 4096; break;
        case 1: REG(0xbc) = *(s32 *)(self + 0x30) / 4096; break;
        case 2: REG(0xc4) = *(s32 *)(self + 0x30) / 4096; break;
        case 3: REG(0xcc) = *(s32 *)(self + 0x30) / 4096; break;
        }
        break;
    case 0x20:
        if ((flags & 0xc) != 4)
            return;
        switch (flags & 3) {
        case 0: REG(0x1dc) = *(s32 *)(self + 0x30) / 4096; break;
        case 1: REG(0x1e4) = *(s32 *)(self + 0x30) / 4096; break;
        case 2: REG(0x1ec) = *(s32 *)(self + 0x30) / 4096; break;
        case 3: REG(0x1f4) = *(s32 *)(self + 0x30) / 4096; break;
        }
        break;
    }
}
