/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitCanvasRectFill ov017_021f1d0c_usa_layout
#define GetGraphicsToolPaletteOffset target_021f5de8
#define FillCanvasRectangle target_02013a84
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


extern s32 target_021a2c88;
s32 GetGraphicsToolPaletteOffset(void *);
void FillCanvasRectangle(void *, s32, s32, s32, s32, s32);

void CommitCanvasRectFill(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[23078];
        s16 field_5a26;
        u8 reserved_5a28[16556];
        u8 field_9ad4;
        u8 reserved_9ad5[367];
        u8 field_9c44;
        u8 reserved_9c45[367];
        u8 field_9db4;
        u8 reserved_9db5[77791];
        s32 field_1cd94;
        u8 reserved_1cd98[19];
        u8 field_1cdab;
        u8 reserved_1cdac[148];
        u8 field_1ce40;
        u8 reserved_1ce41[3839];
        s32 field_1dd40;
        u8 reserved_1dd44[92];
        s32 field_1dda0;
        s32 field_1dda4;
        s32 field_1dda8;
        s32 field_1ddac;
    };
    struct ObjectFields *object=(struct ObjectFields *)arg0;

    s32 outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;
    s32 temp_r0_2;

    temp_r0 = object->field_1cd94;
    if ((temp_r0 != 5) && (temp_r0 != 6)) {
        return;
    }
    if (object->field_1cdab == 0) {
        object->field_1cdab = 1U;
        if (object->field_5a26 == 1) {
            temp_r0_2 = GetGraphicsToolPaletteOffset(arg0);
            outgoing_0 = object->field_1ddac;
            outgoing_4 = temp_r0_2;
            FillCanvasRectangle(((u8 *)&object->field_1ce40) + (target_021a2c88 << 8) + (object->field_1dd40 << 7), object->field_1dda0, object->field_1dda4, object->field_1dda8, outgoing_0, outgoing_4);
        }
        object->field_9ad4 = (u8) (object->field_9ad4 & ~1);
        object->field_9c44 = (u8) ((object->field_9c44 & ~1) | 1);
        object->field_9db4 = (u8) ((object->field_9db4 & ~1) | 1);
    }
}

