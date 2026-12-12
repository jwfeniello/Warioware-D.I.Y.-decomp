/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSceneGridEntryEmpty ov010_021dffc8_usa_context
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u8 target_021a5955;

s32 IsSceneGridEntryEmpty(void *arg0, s32 arg1) {
    if ((&target_021a5955)[arg1] == 0) {
        return 1;
    }
    return 0;
}

