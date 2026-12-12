/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupTransferButtonSprite ov005_022017e8_usa_m2c_globals_sweep_sp2p4_natural
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern u8 target_02203aac[];
void AttachChildToVector_02010eb0(void *, void *);
void SetSpriteAnimParams(void *, s32, s32, s32);

void SetupTransferButtonSprite(void *arg0, s32 arg1, void *arg2, void *arg3) {
    void *temp_r0;
    void *temp_r4;

    temp_r0 = arg0 + (arg1 * 0x10);
    temp_r4 = target_02203aac + (arg1 * 8);
    SetSpriteAnimParams(arg2, M2C_FIELD(temp_r0, s32 *, 0x24D0), M2C_FIELD(temp_r0, s32 *, 0x24D4), (s32) M2C_FIELD(temp_r4, u16 *, 4));
    M2C_FIELD(arg2, s16 *, 0x16C) = (s16) (M2C_FIELD(temp_r4, s16 *, 6) | 8);
    if (arg3 == NULL) {
        return;
    }
    AttachChildToVector_02010eb0(arg3, arg2);
}

