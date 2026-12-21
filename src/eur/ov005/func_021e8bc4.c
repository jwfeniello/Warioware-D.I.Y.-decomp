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
extern M2C_UNK target_020c08ec_a1001;
extern M2C_UNK target_02206320_a1013;
extern M2C_UNK target_02205d40;
extern M2C_UNK target_022071b0_a1014;
extern M2C_UNK target_02205ea8;
extern M2C_UNK target_02205f28;
extern s32 target_021a3460_a1002;
s8 * target_0200c46c_a1000();
void target_021e7b44_a1003();
void target_021fc9ac_a1004();
void target_021fd3b4_a1005();
void target_021fd9f4_a1006();
void target_021fded0_a1007();
void target_021fe138_a1008();
void target_021fe154_a1009();
void target_021ffb5c();
void target_022011e4_a1010();
void target_02202b3c_a1011();
void target_02201b00();
void target_02203ae0_a1012();



void ov005_021e8bc4_eur_family(void *arg0) {
    s32 outgoing_0;

    target_021fc9ac_a1004(arg0);
    target_021e7b44_a1003(arg0);
    target_02203ae0_a1012(arg0, M2C_FIELD(&target_020c08ec_a1001, const Copy2 *, 0x0));
    target_021fd3b4_a1005(arg0, M2C_FIELD(&target_022071b0_a1014, const Copy2 *, 0x0));
    target_022011e4_a1010(arg0);
    target_021fe138_a1008(arg0);
    outgoing_0 = -1;
    target_021fded0_a1007(arg0, 1U, 1, M2C_FIELD(arg0, s32 *, 0x25B8), outgoing_0);
    target_021fe154_a1009(arg0, M2C_FIELD(arg0, s32 *, 0x25B8), 0, 1);
    target_02202b3c_a1011(arg0, 1, 0, 1);
    target_02202b3c_a1011(arg0, 3, 0, 1);
    target_02202b3c_a1011(arg0, 4, 0, 1);
    M2C_FIELD(arg0, Copy2 *, 0x298e4) = M2C_FIELD(&target_02206320_a1013, const Copy2 *, 0xe88);
    target_02202b3c_a1011(arg0, 2, 1, 0);
    target_02202b3c_a1011(arg0, 2, 1, 1);
    target_021fd9f4_a1006(arg0, target_0200c46c_a1000(&target_021a3460_a1002, 0x7001F), 0);
}
