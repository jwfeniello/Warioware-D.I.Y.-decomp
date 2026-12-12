/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitVectorNode_02001e58 main_02001e58_usa_context
#define DestroyVectorStorage_02001ea0 target_02001ea0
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


 DestroyVectorStorage_02001ea0();

void ** InitVectorNode_02001e58(void **arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    DestroyVectorStorage_02001ea0(arg0);
    return arg0;
}

