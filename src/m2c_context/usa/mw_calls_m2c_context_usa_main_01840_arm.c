/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutMenuPanelByMode main_02041bbc_usa_context
#define LayoutTextControlTilemap target_02041be4
#define LayoutMenuPanelBackground target_02042078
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


 LayoutTextControlTilemap();
 LayoutMenuPanelBackground();

void LayoutMenuPanelByMode(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        LayoutTextControlTilemap((void *) arg0);
        return;
    case 1:
        LayoutMenuPanelBackground((void *) arg0);
        return;
    }
}

