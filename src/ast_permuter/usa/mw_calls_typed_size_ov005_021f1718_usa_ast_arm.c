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
extern M2C_UNK target_02205238;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2760;
extern void *target_021a2b90;
s32 target_021efa54(void);
s32 target_021efb34(s32);
s32 target_021efb78(void *);
s32 target_021efbbc(void *);
s32 target_021efc68(s32);
s32 target_021f0774(void *);
s32 target_021f0880(void *);
s8 * target_0200c084(void *, s8 *);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 target_021f08d0(s32);
void * target_021f0910(void);
void target_01ff87cc(void *, s32, s32);
void target_0200aa2c(void *, s16);
void target_0200c250(void *, s32, s32);
void target_0200ea20(void *, s32);
void target_0209561c(u32, s32, u32);
void target_021debec(s8 *, s32, u32, s32, s32, s32);
void target_021ef884(void *, s32, s32);
void target_021efc30(s32 *, s32 *);
void target_021f031c(void *, u32, s32 *, s32);
void target_021f1550(void *, s32);
void target_021f15b0(void *);
void target_021f15f4(void *);
void target_021f46a4(void *);
void target_021fa5b0(void *, s32);
void target_021fa784(void *, u32);
void target_021fbcd8(void *, s8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void target_021fc71c(void *, s8 *, s32);
void target_0220185c(void *, s32, s32, s32);
void target_0220193c(void *);
void target_02201974(void *, M2C_UNK *, s32, s32, s32, u8);
void target_02201b00(void *, void *, s32, s32);
void target_02201bec(void *, s32, s8);
void target_02201e48(void *, s32, s32, u32);
void target_022025a8(void *, u32);
void target_02202800(void *, s32, s32);
void target_02202a90(void *, s32, s32);


void ov005_021f1718_usa_ast(void *arg0)
{
  extern void target_021fc004_a2268080218(void *, s32, Copy2);
  Copy2 local_0_2;
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x7D0));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x7D4))) - 0x70;
  target_021fc004_a2268080218(arg0, 1, local_0_2);
  *((u8 *) (((u8 *) arg0) + 0x264C)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x264C))) & (~0x80));
}



