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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
s32 target_02030a34(void *, s32, s32);
s32 target_02039dbc(void);
u32 target_0200e360(void *);
void target_02001c50(void *, s32);
void target_02005b84(void *, s32);
void target_02005be0(void *, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_0200ef44(void *, s16, s16);
void target_021e8274(void *, void *);
void target_021fd5b0(void *, s32, s32, s32);
void target_021fdb88(void *, s32);
void target_021fe0d0(void *, s32);
void target_021ffe5c(void *, s32);
void target_02202c3c(void *, s32);

void ov019_021ef828_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0, void *arg1) {
    s32 temp_r0;

    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_0200ea20(arg1, 0);
    target_0200ef44(arg1, 0, 0);
    target_0200ea20(arg0 + 0x11C80, 0);
    target_02005be0(arg0 + 0x29E0, 0);
    M2C_FIELD(arg0, u8 *, 0x4364) = (u8) (M2C_FIELD(arg0, u8 *, 0x4364) & ~1);
    target_0200e360(arg0 + 0x4338);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0x1C:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0xE;
        target_02001c50(arg0 + 0x2B730, 0);
        target_021fe0d0(arg0, 0);
        return;
    case 0x3F:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1E;
        target_02001c50(arg0 + 0x2B730, 0);
        target_021fe0d0(arg0, 0);
        return;
    case 0x44:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x42;
        target_02001c50(arg0 + 0x2B730, 0);
        target_021ffe5c(arg0, 0);
        return;
    }
}

void ov019_021ef94c_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0, void *arg1) {
    s32 temp_r0;

    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_0200ea20(arg1, 0);
    target_0200ef44(arg1, 0, 0);
    target_0200ea20(arg0 + 0x11C80, 0);
    target_02005be0(arg0 + 0x29E0, 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0xC:
        if (target_02030a34(M2C_FIELD(&target_021cad24, void **, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B76C)) != 0) {
            M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
            target_02001c50(arg0 + 0x2B730, 0);
            target_021fdb88(arg0, 0);
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0;
        target_02001c50(arg0 + 0x2B730, 0);
        target_021fd5b0(arg0, 1, 1, 0);
        if (target_02039dbc() != 0) {
            target_02005b84(arg0 + 0x29E8, 0x168);
        }
        target_021e8274(arg0, NULL);
        return;
    case 0x1C:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        target_02001c50(arg0 + 0x2B730, 0);
        target_021fdb88(arg0, 0);
        return;
    case 0x3F:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        target_02001c50(arg0 + 0x2B730, 0);
        target_021fdb88(arg0, 0);
        return;
    case 0x44:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x40;
        target_02001c50(arg0 + 0x2B730, 0);
        target_02202c3c(arg0, 0);
        return;
    }
}

void ov019_021efb04_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_0200d814(arg1 + 0x24);
}

