/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strcpy target_020ab428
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_func_ov030_02219f50_arg1 {
    u32 field_0;
    u32 field_4;
    u8 field_8;
    u8 padding_9[255];
    u8 field_108;
    u8 padding_109[255];
    u32 field_208;
    u32 field_20c;
    u32 field_210;
};
struct Data_func_ov030_02219f50_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_02250834;
extern s32 target_02250838;
s32 target_020acf44(M2C_UNK *, u32 *, s32);
s32 target_02219f50(struct Data_func_ov030_02219f50_arg0 *, struct Data_func_ov030_02219f50_arg1 *);
u32 target_02216d20(M2C_UNK *, u8 *, s8 *, s32);
void strcpy(u8 *, u8 *);

u8 ov030_02218e7c_usa_m2c_records_interproc_sweep_sp2p4_natural(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    struct Data_func_ov030_02219f50_arg1 sp4;
    u8 sp0;

    if (target_02219f50((struct Data_func_ov030_02219f50_arg0 *) arg0, &sp4) != 0) {
        if (sp4.field_4 == 6) {
            if (arg1 != NULL) {
                if ((s32) target_02216d20(&target_02250834, &sp0, (s8 *) &sp4.field_8, 0x2F) <= 0) {
                    *arg1 = 0;
                } else {
                    *arg1 = (u8) target_020acf44((s32 *) &sp0, NULL, 0xA);
                }
            }
            if (arg2 != NULL) {
                if ((s32) target_02216d20(&target_02250838, &sp0, (s8 *) &sp4.field_8, 0x2F) <= 0) {
                    *arg2 = 0;
                } else {
                    *arg2 = (u8) target_020acf44((s32 *) &sp0, NULL, 0xA);
                }
            }
        } else {
            if (arg1 != NULL) {
                *arg1 = 0;
            }
            if (arg2 != NULL) {
                *arg2 = 0;
            }
        }
        if (arg3 != NULL) {
            strcpy(arg3, &sp4.field_108);
        }
        return (u8) sp4.field_4;
    }
    if (arg1 != NULL) {
        *arg1 = 0;
    }
    if (arg2 != NULL) {
        *arg2 = 0;
    }
    return 0U;
}

