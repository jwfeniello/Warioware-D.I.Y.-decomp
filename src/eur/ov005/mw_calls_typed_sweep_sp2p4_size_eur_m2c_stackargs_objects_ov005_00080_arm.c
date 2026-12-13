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
extern M2C_UNK target_02207320;
void target_0200eafc();
void target_021fba60();
void target_021fda40();
void target_021fe614();
void target_022007f8();
void target_02202b3c();
void target_02202ecc();
void target_02203888();

void ov005_021e60dc_eur_m2c_stackargs_objects_sweep_sp2p4_both_s(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    s32 outgoing_14;
    s32 outgoing_10;
    u8 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;

    if (arg3 == 0) {
        if (arg1 != 0) {
            target_02202ecc(arg0, 1, 0);
            M2C_FIELD(arg0, Copy2 *, 0x298dc) = M2C_FIELD(&target_02207320, const Copy2 *, 0xe8);
            target_02202b3c(arg0, 1, 1, 0);
            M2C_FIELD(arg0, Copy2 *, 0x298e4) = M2C_FIELD(&target_02207320, const Copy2 *, 0xe0);
            target_02202b3c(arg0, 2, 1, 0);
            outgoing_0 = 0x70051;
            outgoing_4 = -1;
            outgoing_8 = 0x70050;
            outgoing_c = 1;
            outgoing_10 = M2C_FIELD(&target_02207320, s32 *, 0xD8);
            outgoing_14 = M2C_FIELD(&target_02207320, s32 *, 0xDC);
            outgoing_18 = M2C_FIELD(&target_02207320, s32 *, 0xD0);
            outgoing_1c = M2C_FIELD(&target_02207320, s32 *, 0xD4);
            outgoing_20 = M2C_FIELD(&target_02207320, s32 *, 0xC8);
            outgoing_24 = M2C_FIELD(&target_02207320, s32 *, 0xCC);
            target_021fe614(arg0, 0x70010, 0x700A0, 0x7004F, outgoing_0, outgoing_4, outgoing_8, outgoing_c, M2C_FIELD(&target_02207320, const Copy2 *, 0xd8), M2C_FIELD(&target_02207320, const Copy2 *, 0xd0), M2C_FIELD(&target_02207320, const Copy2 *, 0xc8));
            if (arg2 != 0) {
                target_021fba60(arg0, 4U);
            }
        } else if (arg2 == 0) {
            target_02203888(arg0, 0U);
            target_021fba60(arg0, 2U);
            target_021fda40(arg0, 0);
            target_022007f8(arg0, 0);
        }
        target_0200eafc(arg0 + 0x93D4, arg1);
    }
}

