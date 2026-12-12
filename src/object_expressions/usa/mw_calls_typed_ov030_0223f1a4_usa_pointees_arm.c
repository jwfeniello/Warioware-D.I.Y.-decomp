/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitFileHandle target_02098a98
#define FileResetSeekState target_02098dc0
#define FS_OpenFile target_02098d78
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


M2C_UNK InitFileHandle();
M2C_UNK FileResetSeekState();
extern u16 *target_022557c0;
s32 FS_OpenFile();
s32 target_020a1ee0();
s32 target_020a1f60();
s32 target_020a2450();

M2C_UNK * ov030_0223f1a4_usa_pointees(s32 *arg0) {
    union { M2C_UNK value; u8 bytes[72]; } sp0;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    u16 *temp_r1;

    var_r5 = NULL;
    if (*arg0 == 0) {
        var_r4 = NULL;
        goto block_5;
    }
    InitFileHandle(&sp0.value);
    if (FS_OpenFile(&sp0.value, *arg0) == 0) {
        return NULL;
    }
    var_r4 = &sp0.value;
block_5:
    if (target_020a1ee0(var_r4) != 0) {
        M2C_FIELD(target_022557c0, u16 **, 0x1B144) = (u16 *) (((u8 *)(target_022557c0) + 0x2C));
        temp_r1 = M2C_FIELD(target_022557c0, u16 **, 0x1B144);
        if ((temp_r1 != NULL) && (target_020a1f60(var_r4, temp_r1, 0x10000) != 0) && (target_020a2450(arg0, M2C_FIELD(target_022557c0, u16 **, 0x1B144)) != 0)) {
            var_r5 = (M2C_UNK *)1;
        }
    }
    if (var_r4 == &sp0.value) {
        FileResetSeekState();
    }
    return var_r5;
}

