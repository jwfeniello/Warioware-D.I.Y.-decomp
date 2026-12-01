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
extern u64 target_020b3f68_pair();
s32 target_020b3f68(s32, s32);
s32 target_020b4174(s32, s32);
void target_01ff83b0(void *, s32, s32, s32);
void target_01ff87cc(void *, s32, s32);
void target_0200131c(s32, s32 *, s32 *, s32 *, s32 *);
void target_0200ea20(void *, s32);
void target_02011960(void *, s32, s32);
void target_02040c48(void *);
void target_02040e78(void *, void *, s32);
void target_02041598(void *, M2C_UNK *, M2C_UNK *, s32, s32, u8, u8, u8, u8, u8);
void target_020422a8(void *, s32);
void target_02042388(void *, s32);
void target_020423c8(void *);
void target_02042420(void *, void *);
void target_0204246c(void *, void *);
void target_020424b8(void *, void *);
void target_020424ec(void *, void *);
void target_02042520(void *, s32, void *);
void target_02042568(void *, s32, void *);

void main_02040f98_usa_m2c_stackargs_sweep_sp2p4_byte_s(void *arg0, void *arg1, s32 arg2, u8 arg3) {
    u8 outgoing_14;
    u8 outgoing_10;
    u8 outgoing_c;
    u8 outgoing_8;
    u8 outgoing_4;
    s32 outgoing_0;
    void *temp_r0;

    if (arg1 != NULL) {
        M2C_FIELD(arg0, u8 *, 0x1C5) = arg3;
        if (M2C_FIELD(arg0, s32 *, 0x1C8) != 0) {
            target_020422a8(arg0, 0);
        }
        target_02040e78(arg0, arg1, arg2);
        if (M2C_FIELD(arg0, s32 **, 0x224) != NULL) {
            M2C_FIELD(arg1, s8 *, 0x5A) = 0;
            outgoing_0 = 2;
            outgoing_4 = 1;
            outgoing_8 = 0;
            outgoing_c = 0;
            outgoing_10 = 0;
            outgoing_14 = 0;
            target_02041598(arg0, M2C_FIELD(arg0, s32 **, 0x224), ((void *)arg1) + 0x48, 8, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14);
        }
        temp_r0 = M2C_FIELD(arg0, void **, 0x228);
        if (temp_r0 != NULL) {
            target_0200ea20(temp_r0, 0);
        }
        if (M2C_FIELD(arg0, u8 *, 0x1C5) != 0) {
            target_01ff83b0(((void *)arg0) + 0x110, 0, 1, M2C_FIELD(arg0, s32 *, 0x118));
            target_01ff87cc(((void *)arg0) + 0x110, M2C_FIELD(arg0, s32 *, 0xD8), 0x5400);
        }
    }
}

void main_020419f4_usa_m2c_stackargs_sweep_sp2p4_natural_s(void *arg0, void *arg1, s32 arg2, u8 arg3, u8 arg4) {
    s32 *outgoing_0;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 var_r1;
    s32 var_r1_2;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_3;
    void *temp_r0_4;
    void *temp_r6;
    void *temp_r6_2;

    if (arg1 != NULL) {
        sp10 = 0;
        sp4 = 0;
        spC = 1;
        sp8 = 1;
        outgoing_0 = &sp4;
        target_0200131c(arg2, &sp10, &spC, &sp8, outgoing_0);
        temp_r0 = M2C_FIELD(arg1, void **, 0);
        if (temp_r0 != NULL) {
            target_0200ea20(temp_r0, 1);
            target_02011960(M2C_FIELD(arg1, void **, 0), (s32) arg3, target_020b3f68(sp10, 0xA));
        }
        temp_r0_2 = M2C_FIELD(arg1, void **, 4);
        if (temp_r0_2 != NULL) {
            target_0200ea20(temp_r0_2, 1);
            target_02011960(M2C_FIELD(arg1, void **, 4), (s32) arg3, SECOND_REG(target_020b3f68_pair(sp10, 0xA)));
        }
        temp_r6 = M2C_FIELD(arg1, void **, 8);
        if (temp_r6 != NULL) {
            if ((arg4 != 0) || (target_020b4174(spC, 0xA) != 0)) {
                var_r1 = 1;
            } else {
                var_r1 = 0;
            }
            target_0200ea20(temp_r6, var_r1);
            target_02011960(M2C_FIELD(arg1, void **, 8), (s32) arg3, target_020b3f68(spC, 0xA));
        }
        temp_r0_3 = M2C_FIELD(arg1, void **, 0xC);
        if (temp_r0_3 != NULL) {
            target_0200ea20(temp_r0_3, 1);
            target_02011960(M2C_FIELD(arg1, void **, 0xC), (s32) arg3, SECOND_REG(target_020b3f68_pair(spC, 0xA)));
        }
        temp_r6_2 = M2C_FIELD(arg1, void **, 0x10);
        if (temp_r6_2 != NULL) {
            if ((arg4 != 0) || (target_020b4174(sp8, 0xA) != 0)) {
                var_r1_2 = 1;
            } else {
                var_r1_2 = 0;
            }
            target_0200ea20(temp_r6_2, var_r1_2);
            target_02011960(M2C_FIELD(arg1, void **, 0x10), (s32) arg3, target_020b3f68(sp8, 0xA));
        }
        temp_r0_4 = M2C_FIELD(arg1, void **, 0x14);
        if (temp_r0_4 != NULL) {
            target_0200ea20(temp_r0_4, 1);
            target_02011960(M2C_FIELD(arg1, void **, 0x14), (s32) arg3, SECOND_REG(target_020b3f68_pair(sp8, 0xA)));
        }
    }
}

void main_020422a8_usa_m2c_stackargs_sweep_sp2p4_natural_s(void *arg0, s32 arg1) {
    s32 var_r4;
    s32 var_r4_2;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r1_3;
    void *temp_r1_4;
    void *temp_r2;
    void *temp_r2_2;

    if ((arg1 >= 0) && (arg1 < 3)) {
        M2C_FIELD(arg0, s32 *, 0x1C8) = arg1;
    }
    target_02040c48(arg0);
    target_020423c8(arg0);
    temp_r1 = M2C_FIELD(arg0, void **, 0x220);
    if (temp_r1 != NULL) {
        target_02042420(arg0, temp_r1);
    }
    temp_r1_2 = M2C_FIELD(arg0, void **, 0x224);
    if (temp_r1_2 != NULL) {
        target_0204246c(arg0, temp_r1_2);
    }
    temp_r1_3 = M2C_FIELD(arg0, void **, 0x22C);
    if (temp_r1_3 != NULL) {
        target_020424b8(arg0, temp_r1_3);
    }
    temp_r1_4 = M2C_FIELD(arg0, void **, 0x230);
    if (temp_r1_4 != NULL) {
        target_020424ec(arg0, temp_r1_4);
    }
    var_r4 = 0;
    do {
        temp_r2 = M2C_FIELD((arg0 + (var_r4 * 4)), void **, 0x234);
        if (temp_r2 != NULL) {
            target_02042520(arg0, var_r4, temp_r2);
        }
        var_r4 += 1;
    } while (var_r4 < 0xF);
    var_r4_2 = 0;
    do {
        temp_r2_2 = M2C_FIELD((arg0 + (var_r4_2 * 4)), void **, 0x270);
        if (temp_r2_2 != NULL) {
            target_02042568(arg0, var_r4_2, temp_r2_2);
        }
        var_r4_2 += 1;
    } while (var_r4_2 < 6);
    target_02042388(arg0, M2C_FIELD(arg0, s32 *, 0x1C8));
}

void main_02042388_usa_m2c_stackargs_sweep_sp2p4_natural_s(void *arg0, s32 arg1) {
    s32 var_r4;
    s32 var_r5;
    void *temp_r0;

    if (arg1 == 1) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    var_r4 = 0;
    do {
        temp_r0 = M2C_FIELD((arg0 + (var_r4 * 4)), void **, 0x288);
        if (temp_r0 != NULL) {
            target_0200ea20(temp_r0, var_r5);
        }
        var_r4 += 1;
    } while (var_r4 < 3);
}

void main_020424a0_usa_m2c_stackargs_sweep_sp2p4_natural_s(void *arg0, s32 *arg1, s32 arg2) {
    if (arg1 != NULL) {
        M2C_FIELD(arg1, s16 *, 0x14) = (s16) (arg2 + 0x51);
        M2C_FIELD(arg1, s16 *, 0x16) = 0x27;
    }
}

