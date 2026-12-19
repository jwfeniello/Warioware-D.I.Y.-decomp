/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCaseCharacters main_02040bd0_usa_m2c
#define SetRomDirectory target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define gCaseFiles target_020b803c
#define str_Menu_Shop_020c20f0 target_020c20f0
/* NAMES END */
#include "wwdiy/menu_ui.h"

void SetRomDirectory();
void LoadCharacterGraphicsFile();
extern int gCaseFiles[];      /* the case's files; [4] the characters */
extern int str_Menu_Shop_020c20f0;        /* their folder */
#define CASE_FILE_CHARACTERS 4

/* Loads the characters of the packages to the case's BG layer. */
void LoadCaseCharacters(CreationCase *box) {
    SetRomDirectory(&str_Menu_Shop_020c20f0);
    LoadCharacterGraphicsFile(box->layer, gCaseFiles[CASE_FILE_CHARACTERS], 0, 0);
}
