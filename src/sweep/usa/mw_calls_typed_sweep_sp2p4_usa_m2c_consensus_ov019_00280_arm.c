/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 target_0202de40(s32);
s32 target_0202e3b4(s32, s32, s32);
s32 target_0202e504(s32, s32, s32, s32);
s32 target_02206288(void *, s32, s32);
u32 target_0202d690(s32, s32, s32);
u32 target_021e389c(u32, u32, u32);
void target_02005ba4(void *, s32);
void target_02005be0(void *, s32);
void target_021fc764(void *);
void target_02204e44(void *);
void target_02204f40(void *);

void ov019_02204da0_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r0;
    s32 var_r5;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    var_r5 = 1;
    if (temp_r0 == 0) {
        var_r5 = 0;
    }
    if (temp_r0 == 1) {
        var_r5 = 0;
    }
    if (temp_r0 == 2) {
        var_r5 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    target_02005be0(((void *)arg0) + 0x29E0, 0);
    target_021fc764(arg0);
    if (var_r5 != 0) {
        target_02204f40(arg0);
    } else {
        target_02204e44(arg0);
    }
    M2C_FIELD(arg0, u8 *, 0xED04) = (u8) ((M2C_FIELD(arg0, u8 *, 0xED04) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x2F44) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2F44) & ~1) | 1);
    target_02005ba4(((void *)arg0) + 0x29D8, 0xE0);
}

s32 ov019_02206288_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;
    u32 temp_r0;

    temp_r4 = (arg2 * 0x2D0) + (M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89);
    if (target_0202de40(temp_r4) == 0) {
        return 0;
    }
    if (target_021e389c(target_0202d690(temp_r4 + 0x3C, 4, 3), 0U, 1U) != 1) {
        return 1;
    }
    temp_r0 = target_021e389c(target_0202d690(temp_r4 + 0x3C, 0xD, 4), 0U, 0xEU);
    if (temp_r0 == arg1) {
        return 0;
    }
    return target_02206288(arg0, arg1, (s32) temp_r0);
}

s32 ov019_022064a0_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE615) != 0) {
        return 1;
    }
    if ((target_021a2c24 == 4) && (target_0202e3b4((s32) (M2C_FIELD(&target_021cad24, void **, 0xB2C) + 0xBB89), arg1, arg2) == 0)) {
        return 1;
    }
    return 0;
}

s32 ov019_022065a0_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE615) != 0) {
        return 1;
    }
    if ((target_021a2c24 == 4) && (target_0202e504((s32) (M2C_FIELD(&target_021cad24, void **, 0xB2C) + 0xBB89), arg1, arg2, arg3) == 0)) {
        return 1;
    }
    return 0;
}

