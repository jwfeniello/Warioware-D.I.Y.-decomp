/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCasePalette main_02040c04_usa_m2c_sweep_sp2p4_byte
#define SetRomDirectory target_0200136c
#define AllocDynamicBuffer target_02007994
#define FreeDynamicBuffer target_020079c0
#define LoadPaletteFile target_02007a58
#define gCaseFiles target_020b803c
/* NAMES END */
#include "wwdiy/menu_ui.h"

void SetRomDirectory();
void AllocDynamicBuffer();
void FreeDynamicBuffer();
void LoadPaletteFile();
extern int gCaseFiles[];      /* the case's files; [1] the palette */
extern int target_020c20f0;        /* their folder */
#define CASE_FILE_PALETTE 1
/* 8 packages' colours of 16, 8 accents of 4, and 16 more. */
#define CASE_PALETTE_COLORS 0xB0

/* Loads the colours of the packages. */
void LoadCasePalette(CreationCase *box) {
    SetRomDirectory(&target_020c20f0);
    FreeDynamicBuffer(&box->palette);
    AllocDynamicBuffer(&box->palette, CASE_PALETTE_COLORS);
    LoadPaletteFile(&box->palette, gCaseFiles[CASE_FILE_PALETTE], 0);
}
