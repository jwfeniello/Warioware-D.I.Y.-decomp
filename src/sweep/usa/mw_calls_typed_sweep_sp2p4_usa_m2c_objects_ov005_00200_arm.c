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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK target_021e8818();
M2C_UNK target_021e8938();
M2C_UNK target_021fb6cc();
M2C_UNK target_021fbcd8();
M2C_UNK target_021fbd50();
M2C_UNK target_0220193c();
M2C_UNK target_02202800();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205c70;
extern M2C_UNK target_02205c78;
extern M2C_UNK target_02205cc0;
extern M2C_UNK target_02205cd0;
extern M2C_UNK target_022063d8;
extern s32 target_021a2b34;
s32 target_0201dc28();
s32 target_021fc1d8();

void ov005_021e8ed8_usa_m2c_objects_sweep_sp2p4_args(void *arg0) {
    target_021fb6cc();
    target_0220193c(arg0);
    target_021fbcd8(arg0, M2C_FIELD(&target_022063d8, const Copy2 *, 0x0), 1);
    target_02202800(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021e8f34_usa_m2c_objects_sweep_sp2p4_args(M2C_UNK arg0) {
    target_021fbd50(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void ov005_021e9364_usa_m2c_objects_sweep_sp2p4_both(void *arg0) {
    s32 temp_r0;

    target_021fbcd8(arg0, M2C_FIELD(&target_02205cd0, const Copy2 *, 0x0), 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x25E8);
    switch (temp_r0) {
    case 0:
        target_021e8818(arg0);
        break;
    case 1:
        target_021e8938(arg0);
        break;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd28);
    target_021fb6cc(arg0);
    target_02202800(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021e93ec_usa_m2c_objects_sweep_sp2p4_args(void *arg0) {
    target_021fbcd8(arg0, M2C_FIELD(&target_02205cc0, const Copy2 *, 0x0), 0);
    target_02202800(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021e988c_usa_m2c_objects_sweep_sp2p4_args(void *arg0, s32 arg1) {
    if (target_021fc1d8() == 0) {
        return;
    }
    if ((arg1 != 0) && (target_0201dc28(target_021a2b34) == 0)) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x2551) == 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    target_021fbcd8(arg0, M2C_FIELD(&target_02205c78, const Copy2 *, 0x0), 0);
    if (arg1 != 0) {
        target_021fbcd8(arg0, M2C_FIELD(&target_02205c70, const Copy2 *, 0x0), 0);
    }
    target_02202800(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

