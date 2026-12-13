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
extern M2C_UNK target_021c6a28_a1003;
extern s32 target_021a3a24_a1002;
s32 target_0220375c_a1004(s32);
void target_0202bec0_a1000(M2C_UNK *, s32);
void target_020962fc_a1001(void *, u32, u32);



void ov005_02203d70_eur_family(void *arg0, s32 arg1, s32 arg2) {
    target_0202bec0_a1000(&target_021a3a24_a1002, target_0220375c_a1004(arg1));
    if (arg2 == 0) {
        return;
    }
    target_020962fc_a1001(&target_021c6a28_a1003, (arg1 * 0x5B00) + M2C_FIELD(arg0, s32 *, 0x3ab24), 0x5B00U);
}
