/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetObjectAnimationPreviewParams main_02032f98_usa_context
#define UpdateObjectAnimationRecord target_02033140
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


 UpdateObjectAnimationRecord();

void SetObjectAnimationPreviewParams(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s8 var_r1;

    M2C_FIELD(arg0, s32 *, 0xC8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xE0) = arg2;
    M2C_FIELD(arg0, s32 *, 0xE4) = arg3;
    M2C_FIELD(arg0, s32 *, 0xE8) = arg4;
    UpdateObjectAnimationRecord(arg0);
    var_r1 = 0;
    M2C_FIELD(arg0, s32 *, 0xF8) = 0;
    if (arg3 != -1) {
        var_r1 = 1;
    }
    M2C_FIELD(arg0, s8 *, 0xCC) = var_r1;
}

