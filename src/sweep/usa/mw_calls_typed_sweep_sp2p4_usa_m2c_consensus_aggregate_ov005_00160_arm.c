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
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205e40;
extern M2C_UNK target_02205fa0;
s32 target_021e8a3c(void *);
s32 target_021fafc0(void);
s32 target_021ffa80(void *, s32, s32, s32);
s32 target_0220139c(void *);
void target_021e68d8(void *);
void target_021fb6cc(void *);
void target_021fc4c8(void *, s32, s32, s32);
void target_021ff694(void *, s32, void *, s32);
void target_021ff748(void *, s8);
void target_0220185c(void *, s32, s32, s32);

void ov005_021e7cec_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    if (target_021fafc0() == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void ov005_021e80bc_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_021fc4c8(arg0, M2C_FIELD(arg0, s32 *, 0x25B8), M2C_FIELD(&target_02205e40, s32 *, 0), M2C_FIELD(&target_02205e40, s32 *, 4));
}

void ov005_021e8424_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    target_021fb6cc(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x28d5c) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xe58);
    target_0220185c(arg0, 1, 1, 0);
    target_0220185c(arg0, 1, 1, 1);
    target_021e68d8(arg0);
}

void ov005_021e89f4_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    if (target_021e8a3c(M2C_FIELD(arg0, void **, 0x28E7C)) == 0) {
        return;
    }
    target_021ff748(arg0, 6);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x188);
}

void ov005_021e8a5c_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    if (target_021ffa80(arg0, 1, 0, 1) == 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x240);
}

void ov005_021e8b48_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    target_021ff694(arg0, 0, arg0 + 0x25B8, 4);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x2d0);
}

void ov005_021e8b84_usa_m2c_consensus_sweep_sp2p4_aggregate(void *arg0) {
    if (target_021ffa80(arg0, 0, 1, 0) == 0) {
        return;
    }
    if (target_0220139c(arg0) == 0) {
        return;
    }
    target_021ff694(arg0, 0, arg0 + 0x25BC, 4);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x310);
}

