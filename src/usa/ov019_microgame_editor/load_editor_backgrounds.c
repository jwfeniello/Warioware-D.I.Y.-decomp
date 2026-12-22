typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_system.h"

s32 SetRomDirectory();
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
