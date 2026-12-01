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
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 target_020b6384(s32 *, M2C_UNK *, M2C_UNK *, s32);
void target_02005ba4(void *, s32);
void target_02005bbc(void *, s32);
void target_02005be0(void *, s32);
void target_02011960(void *, s32, s32);

u32 ov017_021eb670_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0, void *arg1) {
    u32 temp_r0;
    void *var_r4;

    var_r4 = arg1;
    temp_r0 = (u32) (M2C_FIELD(var_r4, u8 *, 0x21) << 0x19) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    target_02005ba4(((void *)arg0) + 0x2B64, 0x31);
    target_02005bbc(((void *)arg0) + 0x2B84, 0xA7);
    if (var_r4 != NULL) {
        var_r4 = (void *) target_020b6384((s32 *) var_r4, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r4 != NULL) {
        target_02011960(var_r4, 0, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x1DDE8) = -1;
    return (u32) (((void *)arg0) + 0x1D000);
}

void ov017_021eb6fc_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = (void *) target_020b6384((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        target_02011960(var_r1, 0, 0);
    }
    M2C_FIELD(arg0, s32 *, 0x1DDE8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1DDE4) = 0;
    target_02005be0(((void *)arg0) + 0x2B84, 0);
}

u32 ov017_021eb764_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0, void *arg1) {
    u32 temp_r0;
    void *var_r4;

    var_r4 = arg1;
    temp_r0 = (u32) (M2C_FIELD(var_r4, u8 *, 0x21) << 0x19) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    target_02005ba4(((void *)arg0) + 0x2B64, 0x31);
    target_02005bbc(((void *)arg0) + 0x2B84, 0xA7);
    if (var_r4 != NULL) {
        var_r4 = (void *) target_020b6384((s32 *) var_r4, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r4 != NULL) {
        target_02011960(var_r4, 0, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x1DDE8) = 1;
    return (u32) (((void *)arg0) + 0x1D000);
}

u32 ov017_021eb810_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0, void *arg1) {
    u32 temp_r0;
    void *var_r4;

    var_r4 = arg1;
    temp_r0 = (u32) (M2C_FIELD(var_r4, u8 *, 0x21) << 0x19) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    target_02005ba4(((void *)arg0) + 0x2B64, 0x31);
    target_02005bbc(((void *)arg0) + 0x2B84, 0xA7);
    if (var_r4 != NULL) {
        var_r4 = (void *) target_020b6384((s32 *) var_r4, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r4 != NULL) {
        target_02011960(var_r4, 0, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x1DDE4) = -1;
    return (u32) (((void *)arg0) + 0x1D000);
}

u32 ov017_021eb8a8_usa_m2c_stackargs_sweep_sp2p4_byte(void *arg0, void *arg1) {
    u32 temp_r0;
    void *var_r4;

    var_r4 = arg1;
    temp_r0 = (u32) (M2C_FIELD(var_r4, u8 *, 0x21) << 0x19) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    target_02005ba4(((void *)arg0) + 0x2B64, 0x31);
    target_02005bbc(((void *)arg0) + 0x2B84, 0xA7);
    if (var_r4 != NULL) {
        var_r4 = (void *) target_020b6384((s32 *) var_r4, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r4 != NULL) {
        target_02011960(var_r4, 0, 1);
    }
    M2C_FIELD(arg0, s32 *, 0x1DDE4) = 1;
    return (u32) (((void *)arg0) + 0x1D000);
}

