/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Strlen_020ab40c target_020ab40c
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
 target_02092cfc();
extern s8 target_0224f4e8;
extern s8 target_0224f4f4;
extern s8 target_0224f4fc;
extern s8 target_0224f504;
extern s8 target_0224f508;
s32 target_02211ae8();
s8 * target_020ab7b4();
u32 Strlen_020ab40c();

s32 ov030_022112dc_usa_m2c_sweep_cw12_natural(s8 *arg0) {
    s8 sp0;
    u32 temp_r0;

    if (target_02211ae8(arg0, &target_0224f4e8, &target_0224f4f4) != 0) {
        return 1;
    }
    temp_r0 = Strlen_020ab40c(target_020ab7b4(M2C_FIELD(arg0, s8 **, 0x19F8), &target_0224f4fc) + 4);
    if (temp_r0 != 0) {
        target_02092cfc(&sp0, 7, &target_0224f504, temp_r0);
        if (target_02211ae8(arg0, &target_0224f508, &sp0) != 0) {
            return 1;
        }
    }
    return 0;
}

