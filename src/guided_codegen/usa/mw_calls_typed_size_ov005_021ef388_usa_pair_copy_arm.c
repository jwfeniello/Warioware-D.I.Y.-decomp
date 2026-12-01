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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02203928;
extern M2C_UNK target_02203b44;
extern M2C_UNK target_02203b50;
extern M2C_UNK target_02203b5c;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205840;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206280;
extern s32 target_0200c3cc();
extern s32 target_020263b8();
extern s32 target_02026814();
extern s32 target_0202682c();
extern s32 target_0202686c();
extern s32 target_02026894();
extern s32 target_0202d8dc();
extern s32 target_0202d914();
extern s32 target_020386ec();
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 target_021de5a8();
extern s32 target_021ed528();
extern s32 target_021ef72c();
extern s32 target_021ef884();
extern s32 target_021efc98();
extern s32 target_021f007c();
extern s32 target_021f0910();
extern s32 target_021f46a4();
extern s32 target_021f9d50();
extern s32 target_021fae40();
extern s32 target_021fbcd8();
extern s32 target_021fc350();
extern s32 target_021fc71c();
extern s32 target_021fc8ec();
extern s32 target_021fcb2c();
extern s32 target_0220193c();
extern s32 target_02201bec();
extern s32 target_02202800();
extern s32 target_0220298c();
extern s32 target_022029dc();
extern s32 target_02202a90();
extern s32 target_02202f1c();
extern s32 target_0220348c();
extern u8 target_02203b20;
extern u8 target_02203b28;
extern void *target_021a2b90;

void ov005_021ef388_usa_pair_copy(void *arg0) {
    s32 *temp_r5;
    s8 *temp_r0;

    temp_r5 = target_020263b8();
    temp_r0 = target_021ed528((s32) arg0, target_021a2b80, target_021a2bd0);
    *temp_r0 = 1;
    target_02026894((s32) temp_r5, (s32) &target_02203b5c, (s32) (temp_r0 + 4), 1, &target_02203928, 1, target_021ef72c, arg0);
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, s32 *, 0x330)); }
}
