/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMenuCanvasResources ov004_021de5bc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define InitCanvasSurface target_01ff82f0
#define LoadResourceAndBindAnimation target_021de674
/* NAMES END */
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
void InitCanvasSurface(void *, s32, u32);
void LoadResourceAndBindAnimation(void *);

void InitMenuCanvasResources(void *arg0) {
    s32 var_r8;
    s32 var_r9;
    s32 var_r9_2;

    M2C_FIELD(arg0, s8 *, 0x8B8) = 0;
    M2C_FIELD(arg0, s8 *, 0x8B9) = 0;
    LoadResourceAndBindAnimation(arg0);
    var_r8 = 0;
    do {
        InitCanvasSurface((void *) ((var_r8 * 0x28) + (s32) arg0), 0x1C, 0x10U);
        var_r8 += 1;
    } while (var_r8 < 2);
    var_r9 = 0;
    do {
        InitCanvasSurface((void *) ((var_r9 * 0x28) + (s32) (arg0 + 0x50)), 0xA, 2U);
        var_r9 += 1;
    } while (var_r9 < 0x28);
    var_r9_2 = 0;
    do {
        InitCanvasSurface((void *) ((var_r9_2 * 0x28) + (s32) (arg0 + 0x690)), 0x16, 2U);
        var_r9_2 += 1;
    } while (var_r9_2 < 8);
    InitCanvasSurface(arg0 + 0x7D0, 0x14, 2U);
}

