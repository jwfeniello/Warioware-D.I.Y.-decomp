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


M2C_UNK target_02012198();
M2C_UNK target_021e2834();
M2C_UNK target_021e2f24();
extern M2C_UNK target_020bfc00;
extern s32 target_021a2c24;
extern s32 target_021a2ca0;
void target_021df020();
void target_021e0464();

void ov016_021def8c_usa_range_fields(s8 *arg0) {
    s32 var_z;

    target_021e0464();
    if ((target_021a2c24 == 2) && (target_021a2ca0 == 0)) {
        target_021e2834(arg0, 0);
        return;
    }
    target_021df020(arg0);
    target_021e2f24(arg0, 0U);
    target_02012198(arg0 + 0xC2D4, 1, 0x10, 1, 1);
struct Pair {s32 x,y;};*(struct Pair *)(arg0+0xC388)=*(const struct Pair *)&target_020bfc00;
}
