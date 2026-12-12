/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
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
M2C_UNK target_0205ddc8();
M2C_UNK MemFill32_0209561c();
extern M2C_UNK target_02252a08;
extern s32 target_02218530();
extern s32 target_02218df8();
s32 target_0205dd50();
s32 target_0205de24();
s32 target_02245634();

s32 ov030_02218f98_usa_m2c_abi_sweep_sp2p4_natural(void) {
    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && ((u32) (u8) (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1E) + 0xFF) <= 1U)) {
        return 0;
    }
    return 1;
}

void ov030_02218fcc_usa_m2c_abi_sweep_sp2p4_natural(M2C_UNK *arg0) {
    s32 temp_r0;

    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && (target_02218df8() != 0) && (target_02218530() != 0)) {
        temp_r0 = target_02245634(target_02218530(), arg0);
        if ((temp_r0 != 0) && (temp_r0 != -1)) {
            if (target_0205dd50(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 4), temp_r0) != 0) {
                target_0205ddc8(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 4), temp_r0);
            }
        }
    }
    MemFill32_0209561c(arg0, 0, 0xC);
}

s32 ov030_02219060_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, s32 arg1) {
    if (M2C_FIELD(&target_02252a08, void **, 0xC) == NULL) {
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x44) = arg0;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x48) = arg1;
    return 1;
}

s32 ov030_022197a0_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, M2C_UNK *arg1, s32 arg2) {
    M2C_UNK *var_r5;
    s32 var_r4;
    s32 var_r6;

    var_r6 = arg0;
    var_r5 = arg1;
    var_r4 = arg2;
    if ((M2C_FIELD(&target_02252a08, void **, 0xC) == NULL) || (target_02218df8() == 0)) {
        return 0;
    }
    if (var_r6 == -1) {
        var_r6 = M2C_FIELD(*M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4), s32 *, 0x23C);
    }
    if (var_r5 == NULL) {
        var_r5 = *M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4) + 0x3B8;
    }
    if (var_r4 == 0) {
        var_r4 = *M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4) + 0x4B8;
    }
    return target_0205de24(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4), var_r6, var_r5, var_r4);
}

