/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteFrameWidth main_0200ab8c_usa_m2c_stackargs_sweep_sp2p4_frame_40c
#define NNS_G2dMakeCellToOams target_02089b5c
#define GetSpriteFrameEntry target_020883f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 NNS_G2dMakeCellToOams(s32 *, s32, s32, s32 *, s32 *, s32, u32);
void * GetSpriteFrameEntry(void *, u32);

u32 GetSpriteFrameWidth(void *arg0) {
    struct {
        s32 spC;
        u8 pad_10[1020];
    } frame;
    u32 outgoing_8;
    s32 outgoing_4;
    s32 *outgoing_0;

    void *var_r2;

    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        var_r2 = M2C_FIELD(arg0, void **, 0x50);
    } else {
        var_r2 = GetSpriteFrameEntry(M2C_FIELD(arg0, void **, 0x18), (u32) M2C_FIELD(arg0, u16 *, 0));
    }
    outgoing_0 = arg0 + 4;
    outgoing_4 = 0;
    outgoing_8 = 1;
    if (NNS_G2dMakeCellToOams(&frame.spC, 0x80, (s32) var_r2, NULL, outgoing_0, outgoing_4, outgoing_8) == 0) {
        return 0U;
    }
    return (u32) (frame.spC << 7) >> 0x17;
}

