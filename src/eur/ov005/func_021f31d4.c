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
M2C_UNK target_021ef884();
M2C_UNK target_021fb028_a1004();
M2C_UNK target_021fbcd8();
M2C_UNK target_021fd9f4_a1005();
M2C_UNK target_0220193c();
M2C_UNK target_02202800();
extern M2C_UNK target_020c08ec_a1001;
extern M2C_UNK target_021a3460_a1002;
extern M2C_UNK target_02206320_a1006;
extern M2C_UNK target_022055d0;
extern M2C_UNK target_022056a0;
extern M2C_UNK target_022056b0;
extern M2C_UNK target_02205718;
extern M2C_UNK target_02205720;
extern M2C_UNK target_02205760;
extern s32 target_021a3880_a1003;
s32 target_0200c46c_a1000();



void ov005_021f31d4_eur_family(void *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    target_021a3880_a1003 = 0;
    target_021fb028_a1004(arg0, 1, arg1, arg2, arg3, M2C_FIELD(&target_02206320_a1006, const Copy2 *, 0x6b8), M2C_FIELD(&target_020c08ec_a1001, const Copy2 *, 0x0), M2C_FIELD(&target_02206320_a1006, const Copy2 *, 0x6b0), M2C_FIELD(&target_02206320_a1006, const Copy2 *, 0x6a8), M2C_FIELD(&target_02206320_a1006, const Copy2 *, 0x610));
    target_021fd9f4_a1005(arg0, target_0200c46c_a1000(&target_021a3460_a1002, 0x7002C), 0);
}
