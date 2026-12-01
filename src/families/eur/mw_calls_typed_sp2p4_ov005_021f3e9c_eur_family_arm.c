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
M2C_UNK * target_020263b8();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02206320_a1002;
extern M2C_UNK target_022056e0;
extern s32 target_021a2760;
extern void *target_021a3890_a1000;
s32 target_0202686c();
s8 * target_0200c3cc();
void target_0200ea20();
void target_021e452c();
void target_021ef884();
void target_021ef9ec();
void target_021f17ec();
void target_021fd2dc_a1001();
void target_021fc71c();
void target_0220185c();
void target_0220193c();
void target_02202800();
void target_0220356c();



void ov005_021f3e9c_eur_family(void *arg0) {
    Copy2 local_0_2;


    void *temp_r2;

    temp_r2 = target_021a3890_a1000 + 0xF64;
    if (M2C_FIELD(temp_r2, u8 *, 0xE2C) != 0) {
        M2C_FIELD(temp_r2, s8 *, 0xE2F) = 1;
    }
    (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02206320_a1002, s32 *, 0xd40);
    (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02206320_a1002, s32 *, 0xd44) - 0x70;
    target_021fd2dc_a1001(arg0, 1, local_0_2);
}
