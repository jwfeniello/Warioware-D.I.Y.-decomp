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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205598;
extern M2C_UNK target_022056f8;
extern M2C_UNK target_02205ca0;
extern s32 target_021a2760;
extern void *target_021a2b90;
s32 target_021f478c(void *, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
void * target_021fc8ec(void *, u32);
void target_02005ba4(void *, s32);
void target_0200ea20(void *, s32);
void target_0200f274(void *, u16);
void target_020386ec(void *, void *, s32, s32);
void target_021f3d1c(void *, s32, s32, s32);
void target_021f46a4(void *);
void target_021fa5b0(void *, s32);
void target_021fc004(void *, s32, s32, s32);
void target_021fc350(void *, s32, s32);
void target_021fcb2c(void *, s8 *, void *, void *);
void target_0220185c(void *, s32, s32, s32);
void target_0220193c(void *);
void target_02201bec(void *, s32, s8);
void target_02201e48(void *, s32, s32, u32);
void target_0220276c(void *, s32, u8, u8, s32);
void target_02202e40(void *);
void target_0220356c(void *, s32, s32);

void ov005_021f1e04_usa_point_update(void *arg0) {
    extern void target_021fc004_a2268080218(void *, s32, Copy2);
    extern void target_0220276c_a1051944562();
    M2C_UNK outgoing_c;
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;
    void *var_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x25E0) > 0) {
        target_0220185c(arg0, 0x16, 0, 0);
        var_r3 = arg0;
        if (arg0 != NULL) {
            var_r3 = arg0 + 0x38;
        }
        M2C_FIELD(arg0, void **, 0x2684) = var_r3;
        target_0200f274(arg0 + 0x262C, 8U);
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&target_02204fa0, s32 *, 0x750);
            point.y = M2C_FIELD(&target_02204fa0, s32 *, 0x754) - 0x70;
            *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x26E0)) = point;
        }
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
        return;
    }
    outgoing_0 = 0;
    outgoing_4 = 1;
    target_0220276c_a1051944562(arg0, M2C_FIELD(&target_02205598, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    target_021fc004_a2268080218(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    target_0220356c(arg0, 0, 0);
}
