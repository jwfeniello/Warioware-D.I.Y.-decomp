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
extern s32 target_021a2bac;
extern s32 target_021a2c50;
void target_0200ea20(void *, s32);
void target_0202e688(void *);
void target_020346e8(void *, s32);
void target_02039864(void *);
void target_020956d8(void *, u32, u32);
void target_021dee6c(void *, void *);
void target_021def24(void *);
void target_021e6f48(void *, s32);
void target_021ea214(void *);
void target_021ea7ec(void *);
void target_021eac94(void *);
void target_021eadfc(void *);
void target_021eae58(void *, s32);
void target_021eaeac(void *, s32);
void target_021eb0cc(void *);
void target_021f865c(void *, s32, s32);

void ov018_021e794c_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0) {
    target_021eb0cc(arg0);
    target_020346e8(arg0 + 0x2BE4C, 0);
    M2C_FIELD(arg0, s32 *, 0x2B740) = 1;
    target_0202e688((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)));
    target_021f865c(arg0 + 0x2CFB4, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 1);
    target_021ea214(arg0);
    target_021dee6c(arg0 + 0x234B4, arg0 + 0x359C);
    target_021def24(arg0 + 0x234B4);
    target_021ea7ec(arg0);
    target_021eac94(arg0);
    target_021eae58(arg0, 0);
    target_021eaeac(arg0, 0);
}

void ov018_021e7a84_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x2BE68) = 0;
    target_021e6f48(arg0, 0);
    target_0200ea20(arg0 + 0x4924, 1);
    target_020956d8(arg0 + 0x2BBD1, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 0x114U);
    target_021ea214(arg0);
    target_021dee6c(arg0 + 0x234B4, arg0 + 0x359C);
    target_021def24(arg0 + 0x234B4);
    target_021ea7ec(arg0);
    target_021eac94(arg0);
    target_021eadfc(arg0);
    target_021eae58(arg0, 0);
    target_021eaeac(arg0, 0);
    target_021eb0cc(arg0);
    target_02039864(arg0);
}

void ov018_021e973c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    target_020956d8((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (((void *)arg0) + 0x2B9A9), 0x114U);
}

void ov018_021e977c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    target_020956d8(((void *)arg0) + 0x2B9A9, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 0x114U);
}

void ov018_021e97b8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    target_020956d8((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (((void *)arg0) + 0x2BABD), 0x114U);
}

void ov018_021e97f8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    target_020956d8(((void *)arg0) + 0x2BABD, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 0x114U);
}

void ov018_021e98dc_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    target_020956d8((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (((void *)arg0) + 0x2BCE5), 0x114U);
}

