/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePatternPlaybackRotation ov027_021e11bc_usa_m2c_abi_sweep_sp2p4_byte
#define SetWidgetSpritePriority target_0200a90c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetWidgetSpritePriority();
extern u64 target_020b3f68_pair();
s32 _s32_div_f();

void UpdatePatternPlaybackRotation(void *arg0) {
    s32 var_r0;

    var_r0 = _s32_div_f(SECOND_REG(target_020b3f68_pair(M2C_FIELD(arg0, s32 *, 0xD1B8), 0xF0000)) << 8, 0xF0000);
    if (var_r0 < 0) {
        var_r0 += 0x100;
    }
    M2C_FIELD(arg0, s16 *, 0x3004) = (s16) (var_r0 << 8);
    SetWidgetSpritePriority(((void *)arg0) + 0x2FF0);
}

