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

struct Data_func_01ff81fc_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_02008ce4_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_0200904c_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_func_0200a9ac_arg0 {
    u8 padding_0[12];
    s32 field_c;
    s32 field_10;
    u16 field_14;
};
struct Data_func_0200ab0c_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_func_0200eafc_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov005_021dfbf0_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
struct Data_func_ov044_021e9188_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[271024];
    u32 field_422ec;
    u32 field_422f0;
    u8 padding_422f4[8];
    u32 field_422fc;
    u32 field_42300;
    u8 padding_42304[8];
    u32 field_4230c;
    u32 field_42310;
    u8 padding_42314[11500];
    u32 field_45000;
};
struct Data_func_ov044_021e9580_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[271024];
    u32 field_422ec;
    u32 field_422f0;
    u8 padding_422f4[8];
    u32 field_422fc;
    u32 field_42300;
    u8 padding_42304[8];
    u32 field_4230c;
    u32 field_42310;
    u8 padding_42314[11500];
    u32 field_45000;
};
struct Data_func_ov044_021edec8_arg0 {
    u8 padding_0[266740];
    u32 field_411f4;
    u8 padding_411f8[15848];
    u8 field_44fe0;
    u8 padding_44fe1[25];
    u8 field_44ffa;
};
struct Data_func_ov044_021ee368_arg0 {
    u8 padding_0[282618];
    u8 field_44ffa;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a17f8;
extern M2C_UNK target_021a1848;
extern M2C_UNK target_021f1268;
extern M2C_UNK target_021f12c8;
extern M2C_UNK target_021f13c8;
extern s32 target_021f0bac;
s32 target_02005c10(void *);
s32 target_02012974(void *);
void * target_01ff81fc(struct Data_func_01ff81fc_arg0 *);
void * target_02008ce4(struct Data_func_02008ce4_arg0 *);
void target_020027ec(void);
void target_02002918(void *);
void target_02005c44(void *, s32);
void target_0200904c(void *, s32, struct Data_func_0200904c_arg2 *);
void target_0200a9ac(struct Data_func_0200a9ac_arg0 *);
void target_0200ab0c(struct Data_func_0200ab0c_arg0 *, s32);
void target_0200eafc(struct Data_func_0200eafc_arg0 *, s32);
void target_020b6c44(void *, s32, s32, void *);
void target_021dfbf0(struct Data_func_ov005_021dfbf0_arg0 *, M2C_UNK *);
void target_021e4fe8(void *, void *);
void target_021f09c8(void *);

void * ov044_021e9188_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov044_021e9188_arg0 *arg0) {
    arg0->field_0 = (u32) &target_021f1268;
    arg0->field_45000 = (u32) &target_021f13c8;
    arg0->field_38 = (u32) &target_021f12c8;
    if (arg0->field_422ec != 0) {
        target_020027ec();
        arg0->field_422ec = 0;
    }
    if (arg0->field_422f0 != 0) {
        target_020027ec();
        arg0->field_422f0 = 0;
    }
    if (arg0->field_422fc != 0) {
        target_020027ec();
        arg0->field_422fc = 0;
    }
    if (arg0->field_42300 != 0) {
        target_020027ec();
        arg0->field_42300 = 0;
    }
    if (arg0->field_4230c != 0) {
        target_020027ec();
        arg0->field_4230c = 0;
    }
    if (arg0->field_42310 != 0) {
        target_020027ec();
        arg0->field_42310 = 0;
    }
    target_02005c10(&arg0->padding_3c[0xFB4] + 0x44000);
    target_020b6c44(&arg0->padding_3c[0x2B0] + 0x44000, 9, 0x170, target_02012974);
    target_020b6c44(&arg0->padding_42314[0x1B88], 3, 0x170, target_02012974);
    target_02012974(&arg0->padding_42314[0x1A18]);
    target_02012974(&arg0->padding_42314[0x18A8]);
    target_02012974(&arg0->padding_42314[0x1738]);
    target_02012974(&arg0->padding_42314[0x15C8]);
    target_02012974(&arg0->padding_42314[0x1458]);
    target_02012974(&arg0->padding_42314[0x12E8]);
    target_02012974(&arg0->padding_42314[0x1178]);
    target_02012974(&arg0->padding_3c[0x2E0] + 0x43000);
    target_02012974(&arg0->padding_3c[0x170] + 0x43000);
    target_02012974(arg0->padding_3c + 0x43000);
    target_02012974(&arg0->padding_42314[0xBB8]);
    target_02012974(&arg0->padding_42314[0xA48]);
    target_020b6c44(&arg0->padding_42314[0x5F8], 3, 0x170, target_02012974);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x5E4]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x5D0]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x894] + 0x42000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x5A8]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x594]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x580]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x2844] + 0x40000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x558]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x544]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x530]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x7F4] + 0x42000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x508]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4F4]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4E0]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x7A4] + 0x42000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4B8]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4A4]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x490]);
    target_020b6c44(&arg0->padding_42314[0x418], 6, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0x350], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0x288], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0x1C0], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0xF8], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_3c[0x36C] + 0x42000, 5, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_3c[0x308] + 0x42000, 5, 0x14, target_02008ce4);
    target_01ff81fc((struct Data_func_01ff81fc_arg0 *) (&arg0->padding_3c[0x2E0] + 0x42000));
    target_021dfbf0((struct Data_func_ov005_021dfbf0_arg0 *) arg0, &target_021f0bac);
    return arg0;
}

void * ov044_021e9580_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov044_021e9580_arg0 *arg0) {
    arg0->field_0 = (u32) &target_021f1268;
    arg0->field_45000 = (u32) &target_021f13c8;
    arg0->field_38 = (u32) &target_021f12c8;
    if (arg0->field_422ec != 0) {
        target_020027ec();
        arg0->field_422ec = 0;
    }
    if (arg0->field_422f0 != 0) {
        target_020027ec();
        arg0->field_422f0 = 0;
    }
    if (arg0->field_422fc != 0) {
        target_020027ec();
        arg0->field_422fc = 0;
    }
    if (arg0->field_42300 != 0) {
        target_020027ec();
        arg0->field_42300 = 0;
    }
    if (arg0->field_4230c != 0) {
        target_020027ec();
        arg0->field_4230c = 0;
    }
    if (arg0->field_42310 != 0) {
        target_020027ec();
        arg0->field_42310 = 0;
    }
    target_02005c10(&arg0->padding_3c[0xFB4] + 0x44000);
    target_020b6c44(&arg0->padding_3c[0x2B0] + 0x44000, 9, 0x170, target_02012974);
    target_020b6c44(&arg0->padding_42314[0x1B88], 3, 0x170, target_02012974);
    target_02012974(&arg0->padding_42314[0x1A18]);
    target_02012974(&arg0->padding_42314[0x18A8]);
    target_02012974(&arg0->padding_42314[0x1738]);
    target_02012974(&arg0->padding_42314[0x15C8]);
    target_02012974(&arg0->padding_42314[0x1458]);
    target_02012974(&arg0->padding_42314[0x12E8]);
    target_02012974(&arg0->padding_42314[0x1178]);
    target_02012974(&arg0->padding_3c[0x2E0] + 0x43000);
    target_02012974(&arg0->padding_3c[0x170] + 0x43000);
    target_02012974(arg0->padding_3c + 0x43000);
    target_02012974(&arg0->padding_42314[0xBB8]);
    target_02012974(&arg0->padding_42314[0xA48]);
    target_020b6c44(&arg0->padding_42314[0x5F8], 3, 0x170, target_02012974);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x5E4]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x5D0]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x894] + 0x42000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x5A8]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x594]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x580]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x2844] + 0x40000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x558]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x544]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x530]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x7F4] + 0x42000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x508]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4F4]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4E0]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) (&arg0->padding_3c[0x7A4] + 0x42000));
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4B8]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x4A4]);
    target_02008ce4((struct Data_func_02008ce4_arg0 *) &arg0->padding_42314[0x490]);
    target_020b6c44(&arg0->padding_42314[0x418], 6, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0x350], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0x288], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0x1C0], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_42314[0xF8], 0xA, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_3c[0x36C] + 0x42000, 5, 0x14, target_02008ce4);
    target_020b6c44(&arg0->padding_3c[0x308] + 0x42000, 5, 0x14, target_02008ce4);
    target_01ff81fc((struct Data_func_01ff81fc_arg0 *) (&arg0->padding_3c[0x2E0] + 0x42000));
    target_021dfbf0((struct Data_func_ov005_021dfbf0_arg0 *) arg0, &target_021f0bac);
    target_02002918(arg0);
    return arg0;
}

void ov044_021edec8_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov044_021edec8_arg0 *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    target_021f09c8(arg0);
    if (temp_r4 >= 6) {
        target_0200eafc((struct Data_func_0200eafc_arg0 *) &arg0->padding_411f8[0x26E4], 1);
        target_0200a9ac((struct Data_func_0200a9ac_arg0 *) &arg0->padding_411f8[0x27AC]);
    }
    if ((arg0->field_44fe0 != 0) && (temp_r4 >= 6)) {
        target_0200904c(&target_021a17f8, 0, (struct Data_func_0200904c_arg2 *) &arg0->padding_411f8[0x15D4]);
        target_0200904c(&target_021a1848, 0, (struct Data_func_0200904c_arg2 *) (&arg0->padding_0[0x7E0] + 0x42000));
        arg0->field_44fe0 = 0;
    }
    if (temp_r4 < 0x4C) {
        return;
    }
    target_0200ab0c((struct Data_func_0200ab0c_arg0 *) &arg0->padding_411f8[0x1C2C], (s32) (s16) (arg0->field_411f4 + 0x21));
    if (arg0->field_44ffa != 0) {
        return;
    }
    target_02005c44(&arg0->padding_0[0xFF0] + 0x44000, 0x11E);
    target_021e4fe8(arg0, &arg0->padding_0[0xFF0] + 0x44000);
    arg0->field_44ffa = 1;
}

void ov044_021ee368_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov044_021ee368_arg0 *arg0, s32 arg1) {
    s32 temp_r5;

    temp_r5 = arg1 >> 0xC;
    if ((arg0->field_44ffa == 0) && (temp_r5 >= 0x6E)) {
        target_02005c44(&arg0->padding_0[0xFF0] + 0x44000, 0x11D);
        target_021e4fe8(arg0, &arg0->padding_0[0xFF0] + 0x44000);
        arg0->field_44ffa = 1;
    }
    if (temp_r5 < 0x15) {
        return;
    }
    target_0200eafc((struct Data_func_0200eafc_arg0 *) &arg0->padding_0[0x438DC], 1);
    target_0200a9ac((struct Data_func_0200a9ac_arg0 *) &arg0->padding_0[0x439A4]);
}

