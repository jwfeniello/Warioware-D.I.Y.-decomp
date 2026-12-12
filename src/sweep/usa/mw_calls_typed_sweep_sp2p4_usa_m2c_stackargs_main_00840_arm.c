/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocChannelBufferAligned main_0201e23c_usa_m2c_stackargs_sweep_sp2p4_natural
#define CallChannelFreeCallback main_0201e2ac_usa_m2c_stackargs_sweep_sp2p4_natural
#define MemCopyWrapper target_0201856c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void MemCopyWrapper(s32);

s32 AllocChannelBufferAligned(void *arg0, s32 arg1) {
    s32 (*temp_r1)(s32);
    s32 var_r4;

    var_r4 = 0;
    if (M2C_FIELD(arg0, s32 (**)(s32), 4) == NULL) {
        MemCopyWrapper(0x176A);
    }
    temp_r1 = M2C_FIELD(arg0, s32 (**)(s32), 4);
    if (temp_r1 != NULL) {
        var_r4 = temp_r1(arg1);
    }
    if (var_r4 == 0) {
        MemCopyWrapper(0x176D);
    }
    if (var_r4 & 0x1F) {
        MemCopyWrapper(0x176E);
    }
    return var_r4;
}

void CallChannelFreeCallback(void *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);

    if (M2C_FIELD(arg0, M2C_UNK (**)(s32), 8) == NULL) {
        MemCopyWrapper(0x1774);
    }
    if (arg1 == 0) {
        MemCopyWrapper(0x1775);
    }
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 8);
    if ((temp_r1 != NULL) && (arg1 != 0)) {
        temp_r1(arg1);
    }
}

