/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetActiveChannelMask_0201996c main_0201996c_usa_m2c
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




u32 GetActiveChannelMask_0201996c(void *arg0, s32 arg1) {
    u32 var_lr;
    u32 var_r4;

    var_lr = 0;
    var_r4 = 0;
    do {
        if ((arg1 == 0) && (var_r4 == M2C_FIELD(arg0, u8 *, 4))) {

        } else if ((var_r4 < 0x10U) && (M2C_FIELD(((var_r4 * 0xC) + (s32) arg0), u8 *, 0x1520) != 0)) {
            var_lr |= 1 << var_r4;
        }
        var_r4 += 1;
    } while (var_r4 < 0x10U);
    return var_lr;
}

