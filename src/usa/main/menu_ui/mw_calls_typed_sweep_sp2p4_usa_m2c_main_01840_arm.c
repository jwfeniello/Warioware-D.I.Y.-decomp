/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCasePalette main_02040c04_usa_m2c_sweep_sp2p4_byte
#define SetRomDirectory target_0200136c
#define AllocPalette target_02007994
#define FreePalette target_020079c0
#define LoadPaletteFile target_02007a58
#define gCaseFiles target_020b803c
#define str_Menu_Shop_020c20f0 target_020c20f0
/* NAMES END */
#include "wwdiy/menu_ui.h"

void SetRomDirectory();
void AllocPalette();
void FreePalette();
void LoadPaletteFile();
extern int gCaseFiles[];      /* the case's files; [1] the palette */
extern int str_Menu_Shop_020c20f0;        /* their folder */
#define CASE_FILE_PALETTE 1
/* 8 packages' colours of 16, 8 accents of 4, and 16 more. */
#define CASE_PALETTE_COLORS 0xB0

/* Loads the colours of the packages. */
void LoadCasePalette(CreationCase *box) {
    SetRomDirectory(&str_Menu_Shop_020c20f0);
    FreePalette(&box->palette);
    AllocPalette(&box->palette, CASE_PALETTE_COLORS);
    LoadPaletteFile(&box->palette, gCaseFiles[CASE_FILE_PALETTE], 0);
}
