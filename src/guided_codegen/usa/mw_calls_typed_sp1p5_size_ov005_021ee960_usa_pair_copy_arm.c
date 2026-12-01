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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205908;
extern M2C_UNK target_02205fa0;
extern s32 target_02005ba4();
extern s32 target_0200c084();
extern s32 target_0200c250();
extern s32 target_0200c3cc();
extern s32 target_02011960();
extern s32 target_02037bd4();
extern s32 target_020386ec();
extern s32 target_02088374();
extern s32 target_020b6384();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2b80;
extern s32 target_021a2b84;
extern s32 target_021a2b90;
extern s32 target_021a2bb8;
extern s32 target_021a2bc8;
extern s32 target_021a2bd0;
extern s32 target_021a2bd8;
extern s32 target_021ed528();
extern s32 target_021ed7dc();
extern s32 target_021eda80();
extern s32 target_021ee154();
extern s32 target_021f9d50();
extern s32 target_021fbcd8();
extern s32 target_021fc004();
extern s32 target_021fc1d8();
extern s32 target_021fc350();
extern s32 target_021fc71c();
extern s32 target_021fc8ec();
extern s32 target_021fcb2c();
extern s32 target_0220185c();
extern s32 target_0220193c();
extern s32 target_02201e48();
extern s32 target_022021d4();
extern s32 target_022022b0();
extern s32 target_022026c4();
extern s32 target_02202800();
extern s32 target_02202954();
extern s32 target_02202ae0();
extern s32 target_02202e40();
extern s32 target_02202ec4();
extern s32 target_02202f1c();
extern s32 target_022034c8();
extern s32 target_02203508();

void ov005_021ee960_usa_pair_copy(void *arg0) {
    s32 sp0;
    s32 temp_r1;
    void *temp_r4;

    temp_r4 = target_021ed528(arg0, target_021a2b80, target_021a2bd0);
    sp0 = 0;
    temp_r1 = target_02202954((s32) arg0, (void **) target_021a2b80, &sp0);
    if (M2C_FIELD(temp_r4, s32 *, 0x14) == sp0) {
        target_02203508((u32 *) arg0, temp_r1, sp0, 0);
    } else {
        target_022034c8((u32 *) arg0, temp_r1, sp0, 0);
    }
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, s32 *, 0x498)); }
}
