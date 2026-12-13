/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorBackgrounds ov019_021f168c_usa_m2c_sweep_sp2p4_byte
#define LoadBackgroundDefault target_02007f08
#define gPalettes target_021a0a6c
#define LoadTwoResources target_0200136c
#define LoadMicrogameDisplayPalettes target_02034480
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

 LoadTwoResources();
 LoadBackgroundDefault();
 LoadMicrogameDisplayPalettes();
extern M2C_UNK gPalettes;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f18c;
extern M2C_UNK target_0220f354;

/* Loads the editor's resources (data_0220f170) and two backgrounds
 * (data_0220f354 with 0x34, data_0220f18c with 0x18), then refreshes
 * the palettes of the object view when `updatePalettes` is nonzero. */
void LoadEditorBackgrounds(MicrogameEditor *editor, s32 updatePalettes) {
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&gPalettes, 0x34, &target_0220f354, 0);
    LoadBackgroundDefault(&gPalettes, 0x18, &target_0220f18c, 0);
    if (updatePalettes == 0) {
        return;
    }
    LoadMicrogameDisplayPalettes(&editor->stageDisplay);
}
