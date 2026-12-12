/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneResourceDefault main_02007a58_usa_context
#define LoadBackgroundDefault main_02007f08_usa_context
#define LoadPaletteFile_02007a6c target_02007a6c
#define LoadPaletteFile_02007f28 target_02007f28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 LoadPaletteFile_02007a6c();
 LoadPaletteFile_02007f28();

void LoadSceneResourceDefault(s32 arg0, s32 arg1, s32 arg2) {
    LoadPaletteFile_02007a6c((void *) arg0, (s32 *) arg1, arg2, 0, 0U);
}

void LoadBackgroundDefault(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    LoadPaletteFile_02007f28((void *) arg0, arg1, (s32 *) arg2, arg3, 0, 0U);
}

