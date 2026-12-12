/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndClearFlag_021ded18 ov013_021ded18_usa_context
#define InitPreviewSceneDisplay target_021df0e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 InitPreviewSceneDisplay();
extern u8 target_021a2b5e;

void ExitSceneAndClearFlag_021ded18(void *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x74) != 0x1C) {
        target_021a2b5e = 0;
    }
    InitPreviewSceneDisplay(arg0);
}

