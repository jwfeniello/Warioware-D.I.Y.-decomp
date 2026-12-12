/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordTempoAnimation ov007_021e3640_usa_m2c_abi_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define ComputeRecordTempoValue target_02031e90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetSpriteAnimationIndex();
extern u64 target_020b3f68_pair();
s32 ComputeRecordTempoValue();
u16 _s32_div_f();

void SetRecordTempoAnimation(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x11FB0);
    if (temp_r0 == 0) {
        SetSpriteAnimationIndex(((void *)arg0) + 0x3734, 0x50);
        SetSpriteAnimationIndex(((void *)arg0) + 0x38A4, 0x50);
        SetSpriteAnimationIndex(((void *)arg0) + 0x3A14, 0x50);
        return;
    }
    temp_r0_2 = ComputeRecordTempoValue(temp_r0 + 0x100);
    SetSpriteAnimationIndex(((void *)arg0) + 0x3734, (s16) (_s32_div_f(temp_r0_2, 0x3C) + 0x50));
    temp_r1 = SECOND_REG(target_020b3f68_pair(temp_r0_2, 0x3C));
    SetSpriteAnimationIndex(((void *)arg0) + 0x38A4, (s16) (_s32_div_f(temp_r1, 0xA) + 0x50));
    SetSpriteAnimationIndex(((void *)arg0) + 0x3A14, (s16) (SECOND_REG(target_020b3f68_pair(temp_r1, 0xA)) + 0x50));
}

