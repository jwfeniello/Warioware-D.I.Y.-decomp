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
extern M2C_UNK (*target_022566b4)();
extern M2C_UNK target_0224f0c0;
extern M2C_UNK target_0225624c;
extern M2C_UNK target_02256254;
extern M2C_UNK target_022566bc;
s32 target_02248f04(s8 *, s8 *, s32);
void  target_022470a0_a2(s32, s32);
void target_02247498(void *);

void ov030_02247574_usa_recovered_types(void) {
    s32 var_r1;

    var_r1 = M2C_FIELD(&target_0225624c, s32 *, 4);
    if (M2C_FIELD(&target_0225624c, s32 *, 0) == var_r1) {
        return;
    }
    do {
        target_022470a0_a2(0, *(u32 *)((u8 *)&target_02256254 + ((var_r1 * 8))));
        target_02247498(M2C_FIELD(((u8 *)&target_02256254 + (M2C_FIELD(&target_0225624c, s32 *, 4) * 8)), void **, 4));
        var_r1 = (M2C_FIELD(&target_0225624c, s32 *, 4) + 1) & 7;
        M2C_FIELD(&target_0225624c, s32 *, 4) = var_r1;
    } while (M2C_FIELD(&target_0225624c, s32 *, 0) != var_r1);
}
