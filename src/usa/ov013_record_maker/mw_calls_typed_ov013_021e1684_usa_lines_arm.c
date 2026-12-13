/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyRecordEditLock ov013_021e1684_usa_lines
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/record_home.h"

extern int gEditLock;
extern SaveManagerHigh gSaveManagerHigh;
extern void SetControlVisibility();
extern void SetEntryAnimation();

/* Applies the edit lock to the buttons. A read-only record: the song page
 * shows the Make/Delete list in place of the lone Make button, Save, the
 * third menu button, Ship, Delete and the title button are hidden, and
 * the two Make buttons get entry animations 4 and 2. With
 * RECORD_HOME_EDIT_2 the title button is hidden when the record's lock
 * byte is set. */
void ApplyRecordEditLock(RecordHome *home)

{
  if (gEditLock == RECORD_HOME_EDIT_READ_ONLY) {
    if (home->pageTabGroup.selected == RECORD_HOME_PAGE_SONG) {
      SetControlVisibility(&home->makeList,0);
      SetControlVisibility(&home->editList,1);
    }
    SetControlVisibility(&home->menuButtons[HOME_BUTTON_SAVE],0);
    SetControlVisibility(&home->menuButtons[HOME_BUTTON_SCENE_25],0);
    SetControlVisibility(&home->menuButtons[HOME_BUTTON_SHIP],0);
    SetControlVisibility(&home->editButtons[1],0);
    SetEntryAnimation(&home->makeButton,0,4);
    SetEntryAnimation(&home->editButtons[0],0,2);
    SetControlVisibility(&home->nameButton,0);
    return;
  }
  if (gEditLock != RECORD_HOME_EDIT_2) {
    return;
  }
  if (((unsigned char *)gSaveManagerHigh.writeRecord)[RECORD_HOME_LOCK_BYTE] == '\0') {
    return;
  }
  SetControlVisibility(&home->nameButton,0);
  return;
}
