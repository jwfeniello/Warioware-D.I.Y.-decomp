/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollValueTop ov005_021e3bb0_usa_m2c_sweep_sp2p4_byte
#define SetScrollValueBottom_021e3bd0 ov005_021e3bd0_usa_m2c_sweep_sp2p4_byte
#define GetStringData ov005_021e3c0c_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSpriteAnimationIndex();

void SetScrollValueTop(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xB628) = arg1;
    SetSpriteAnimationIndex(((void *)arg0) + 0xACF8, (s32) M2C_FIELD(arg0, s16 *, 0xB628));
}

void SetScrollValueBottom_021e3bd0(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0xB62A) = arg1;
    SetSpriteAnimationIndex(((void *)arg0) + 0xAE68, (s32) M2C_FIELD(arg0, s16 *, 0xB62A));
}

void * GetStringData(M2C_UNK *arg0) {
    if (((u32) (M2C_FIELD(arg0, s32 *, 0) << 0x1F) >> 0x1F) == 0) {
        return ((void *)arg0) + 1;
    }
    return M2C_FIELD(arg0, void **, 8);
}

