/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorBackgrounds ov019_021f168c_usa_m2c_sweep_sp2p4_byte
#define LoadPaletteFileForTarget target_02007f08
#define gPalettes target_021a0a6c
#define SetRomDirectory target_0200136c
#define LoadMicrogameDisplayPalettes target_02034480
#define gMicrogameEditorFolder target_0220f170
#define str_GTCEO0_NCLR target_0220f18c
#define str_GTCEB0_NCLR target_0220f354
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

s32 SetRomDirectory();
s32 LoadPaletteFileForTarget();
s32 LoadMicrogameDisplayPalettes();
extern u8 gPalettes[];
extern u8 gMicrogameEditorFolder[];  /* Menu/GTC */
extern u8 str_GTCEO0_NCLR[];  /* GTCEO0.NCLR */
extern u8 str_GTCEB0_NCLR[];  /* GTCEB0.NCLR */

/* Loads the editor's resources (Menu/GTC) and two backgrounds
 * (GTCEB0.NCLR with 0x34, GTCEO0.NCLR with 0x18), then refreshes
 * the palettes of the object view when `updatePalettes` is nonzero. */
void LoadEditorBackgrounds(MicrogameEditor *editor, s32 updatePalettes) {
    SetRomDirectory(gMicrogameEditorFolder);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_GTCEB0_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x18, str_GTCEO0_NCLR, 0);
    if (updatePalettes == 0) {
        return;
    }
    LoadMicrogameDisplayPalettes(&editor->stageDisplay);
}
