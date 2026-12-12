/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitVectorNode_0200dc38 main_0200dc38_usa_context
#define DestroyVectorStorage_0200dc54 target_0200dc54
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


 DestroyVectorStorage_0200dc54();

u32 * InitVectorNode_0200dc38(u32 *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    DestroyVectorStorage_0200dc54(arg0);
    return arg0;
}

