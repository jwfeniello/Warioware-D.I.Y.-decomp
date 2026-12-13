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
M2C_UNK target_0200ab0c();
M2C_UNK target_0200eafc();
M2C_UNK target_021efe80();
M2C_UNK target_021eff00();
M2C_UNK target_021effe0();
M2C_UNK target_021f02f8();
M2C_UNK target_021f047c();
M2C_UNK target_021f04e8();
extern M2C_UNK target_021f0658;
extern M2C_UNK target_021f065c;
extern M2C_UNK target_021f0660;
extern M2C_UNK target_021f0664;
extern M2C_UNK target_021f0668;
extern M2C_UNK target_021f0810;
extern M2C_UNK target_021f0814;
extern M2C_UNK target_021f0818;
extern M2C_UNK target_021f081c;
extern M2C_UNK target_021f0820;
extern M2C_UNK target_021f0f04;
extern M2C_UNK target_021f0f08;
extern M2C_UNK target_021f0f0c;
extern M2C_UNK target_021f0f10;
extern M2C_UNK target_021f0f14;
s16 target_021f03ec();
s32 target_0200c594();
s32 target_0200c5c4();
s32 target_0200c634();
void target_021efe00();

void ov038_021ece70_eur_m2c_flowtables_sweep_sp2p4_loop24_s(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 0x3D) {
        M2C_FIELD(arg0, s32 *, 0x44748) = target_0200c594(temp_r4, 0, 0x3C, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    }
    if (temp_r4 >= 0x5B) {
        target_0200ab0c(arg0 + 0x43280, target_021f03ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 0x3D) {
        target_0200ab0c(arg0 + 0x43280, target_021f03ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 4));
    }
    var_r3 = 0;
    while (var_r3 < 0xE) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021f0810 + (temp_r5))) {
            target_021efe00(arg0, *(u32 *)((u8 *)&target_021f0814 + (temp_r5)));
            temp_r4_2 = *(u32 *)((u8 *)&target_021f0818 + (temp_r5));
            target_021eff00(arg0, temp_r4_2);
            target_021efe80(arg0, *(u32 *)((u8 *)&target_021f081c + (temp_r5)));
            target_021effe0(arg0, *(u32 *)((u8 *)&target_021f0820 + (temp_r5)));
            if (temp_r4_2 != 0) {
                target_021f02f8(arg0, 0);
                return;
            }
            target_021f02f8(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

void ov038_021eda7c_eur_m2c_flowtables_sweep_sp2p4_loop24_s(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 >= 0x10) {
        target_0200ab0c(arg0 + 0x43280, target_021f03ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 6));
    } else if (temp_r4 >= 9) {
        target_0200ab0c(arg0 + 0x43280, target_021f03ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 1));
    }
    if (temp_r4 <= 0xF) {
        M2C_FIELD(arg0, s32 *, 0x44758) = target_0200c594(temp_r4, 0, 0xF, 0x280000, 0x1A0000);
    } else if (temp_r4 <= 0x2D) {
        target_021f04e8(arg0, 0x11, 9);
    } else {
        M2C_FIELD(arg0, s32 *, 0x44758) = target_0200c5c4(temp_r4, 0x2D, 0x69, 0x1A0000, -0x80000);
        target_021f04e8(arg0, 9, 9);
    }
    target_021f047c(arg0, (s32) M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC);
    M2C_FIELD(arg0, s32 *, 0x44748) = target_0200c594(temp_r4, 1, 0x69, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    var_r3 = 0;
    while (var_r3 < 4) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021f0658 + (temp_r5))) {
            target_021efe00(arg0, *(u32 *)((u8 *)&target_021f065c + (temp_r5)));
            target_021eff00(arg0, *(u32 *)((u8 *)&target_021f0660 + (temp_r5)));
            target_021efe80(arg0, *(u32 *)((u8 *)&target_021f0664 + (temp_r5)));
            target_021effe0(arg0, *(u32 *)((u8 *)&target_021f0668 + (temp_r5)));
            target_021f02f8(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

void ov038_021ee5fc_eur_m2c_flowtables_sweep_sp2p4_loop24_s(void *arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r3;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 >= 0xEA) {
        M2C_FIELD(arg0, s16 *, 0x4447C) = (s16) target_0200c5c4(temp_r4, 0xEA, 0xF0, 0x80, -0x80);
    } else if ((temp_r4 < 0x27) && (temp_r4 >= 0x1F)) {
        M2C_FIELD(arg0, s16 *, 0x4447C) = (s16) target_0200c634(temp_r4, 0x1F, 0x26, 0x180, 0x80);
        target_0200eafc(arg0 + 0x44468, 1);
    }
    if (temp_r4 >= 0xE2) {
        target_0200ab0c(arg0 + 0x43280, target_021f03ec(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 0));
    }
    M2C_FIELD(arg0, s32 *, 0x44748) = target_0200c594(temp_r4, 0, 0xF0, M2C_FIELD(arg0, s32 *, 0x4474C), M2C_FIELD(arg0, s32 *, 0x44750));
    var_r3 = 0;
    while (var_r3 < 0x20) {
        temp_r5 = var_r3 * 0x14;
        if (temp_r4 <= (s32) *(u32 *)((u8 *)&target_021f0f04 + (temp_r5))) {
            target_021efe00(arg0, *(u32 *)((u8 *)&target_021f0f08 + (temp_r5)));
            target_021eff00(arg0, *(u32 *)((u8 *)&target_021f0f0c + (temp_r5)));
            target_021efe80(arg0, *(u32 *)((u8 *)&target_021f0f10 + (temp_r5)));
            target_021effe0(arg0, *(u32 *)((u8 *)&target_021f0f14 + (temp_r5)));
            target_021f02f8(arg0, 1);
            return;
        }
        var_r3 += 1;
    }
    return;
}

