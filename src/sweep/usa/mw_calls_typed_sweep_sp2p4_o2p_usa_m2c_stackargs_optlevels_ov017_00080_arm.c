/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorObjectNameAndShow ov017_021ec440_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define GetObjectNameString target_02031018
#define SetAnimationActive target_0200ee2c
#define DrawSpriteText_020376c4 target_020376c4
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
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
s32 GetObjectNameString(s32, s32, s32);
void SetAnimationActive(void *, s32);
void DrawSpriteText_020376c4(void *, M2C_UNK *, s32);

void DrawEditorObjectNameAndShow(void *arg0) {
    s32 var_r7;

    DrawSpriteText_020376c4(arg0 + 0x17EB0, (s32 *) GetObjectNameString(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, M2C_FIELD(arg0, s32 *, 0x1CDBC)), 0xE);
    var_r7 = 0;
    do {
        SetAnimationActive((void *) (((var_r7 + 0x23) * 0x170) + (s32) (arg0 + 0x14AF0)), 1);
        var_r7 += 1;
    } while (var_r7 < 2);
}

