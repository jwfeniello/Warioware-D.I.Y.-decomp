/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define WM_GetNextTgid target_0209ede8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 MemCopyAsm();
 target_02240528();
extern void *target_022557cc;
s32 target_0223fbb8();
s32 target_0223fbec();
u16 WM_GetNextTgid();

void ov030_02241000_usa_m2c_sweep_sp2p4_natural(void) {
    target_02240528(M2C_FIELD(target_022557cc, s32 *, 0xAC8));
    M2C_FIELD(target_022557cc, s8 *, 0xA90) = 1;
    M2C_FIELD(target_022557cc, u16 *, 0x648) = WM_GetNextTgid();
    MemCopyAsm(M2C_FIELD(target_022557cc, s32 *, 0xAA4), target_022557cc + 0xA50, 0x40);
    M2C_FIELD(target_022557cc, s8 *, 0xA93) = 0;
    M2C_FIELD(target_022557cc, s32 *, 0x204) = 0;
    M2C_FIELD(target_022557cc, u16 *, 0x648) = (u16) (M2C_FIELD(target_022557cc, u16 *, 0x648) + 1);
}

s32 ov030_022419a8_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    s32 temp_r0;

    temp_r0 = target_0223fbec(arg0 + 0xA);
    if (temp_r0 == 0) {
        return 0;
    }
    M2C_FIELD((target_022557cc + ((temp_r0 - 1) * 4)), s32 *, 0xAA0) = target_0223fbb8();
    return 1;
}

