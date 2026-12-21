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
