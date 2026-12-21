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
