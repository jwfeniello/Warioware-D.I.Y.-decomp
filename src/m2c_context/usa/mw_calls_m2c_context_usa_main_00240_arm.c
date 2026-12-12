/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneResourceDefault main_02007a58_usa_context
#define LoadBackgroundDefault main_02007f08_usa_context
#define LoadPaletteFile_02007a6c target_02007a6c
#define LoadPaletteFile_02007f28 target_02007f28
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


 LoadPaletteFile_02007a6c();
 LoadPaletteFile_02007f28();

void LoadSceneResourceDefault(s32 arg0, s32 arg1, s32 arg2) {
    LoadPaletteFile_02007a6c((void *) arg0, (s32 *) arg1, arg2, 0, 0U);
}

void LoadBackgroundDefault(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    LoadPaletteFile_02007f28((void *) arg0, arg1, (s32 *) arg2, arg3, 0, 0U);
}

