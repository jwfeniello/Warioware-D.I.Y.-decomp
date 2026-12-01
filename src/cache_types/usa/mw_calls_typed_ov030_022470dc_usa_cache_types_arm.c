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
M2C_UNK target_0224a734();
M2C_UNK target_0224a758();
extern M2C_UNK target_0224f0c0;
extern M2C_UNK target_02256740;
extern M2C_UNK target_02256748;
extern s32 target_02247158();
extern s32 target_02248f04();
extern u8 target_0224f104;
s32 target_0207a64c();
s32 target_022163b8();
s32 target_02248fcc();

s32 ov030_022470dc_usa_cache_types(void *arg0, s32 arg1, s32 arg2, short arg3) {
    struct {
        s8 sp0;
        s8 sp1;
        s16 sp2;
        s32 sp4;
    } frame;




    s32 var_r0;
    u16 temp_r3;

    temp_r3 = arg3;
    frame.sp0 = 8;
    frame.sp1 = 2;
    frame.sp2 = (u8) ((s32) temp_r3 >> 8) | ((temp_r3 << 8) & 0xFF00);
    frame.sp4 = arg2;
    if (target_0207a64c(arg1, &frame.sp0) < 0) {
        if (M2C_FIELD(arg0, s32 *, 4) != 0) {
            var_r0 = -0x3EA;
        } else {
            var_r0 = -0x3E9;
        }
        return var_r0;
    }
    return 0;
}
