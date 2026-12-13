/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMakerReadOnly ov012_021e9768_usa_UpdateCreationModeWidgets
#define SetControlVisibility target_0200ea20
#define gEditLock target_021a2c24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern int gEditLock, gMakerAssemblyItem;
void SetControlVisibility(void *control, int visible);
}

/* Read only (MAKER_EDIT_READ_ONLY): hides the save, test play and ship
 * buttons and every editing button but the edit (view) button of the
 * part panel, which is hidden too for the command text and the info tab.
 * Nothing changes under the other edit locks. */
extern "C" void ApplyMakerReadOnly(MicrogameMaker *scene) {
  switch (gEditLock) {
  case MAKER_EDIT_READ_ONLY:
    SetControlVisibility(&scene->gameButtons[GAME_BUTTON_SAVE], 0);
    SetControlVisibility(&scene->gameButtons[GAME_BUTTON_TEST_PLAY], 0);
    SetControlVisibility(&scene->gameButtons[GAME_BUTTON_SHIP], 0);
    SetControlVisibility(&scene->newPartButtons[PART_BUTTON_EDIT], 0);
    SetControlVisibility(&scene->newPartButtons[PART_BUTTON_IMPORT], 0);
    SetControlVisibility(&scene->partButtons[PART_BUTTON_DELETE], 0);
    SetControlVisibility(&scene->objectButtons[OBJECT_BUTTON_COPY], 0);
    SetControlVisibility(&scene->objectButtons[OBJECT_BUTTON_DELETE], 0);
    SetControlVisibility(&scene->objectButtons[OBJECT_BUTTON_NAME], 0);
    SetControlVisibility(&scene->partButtons[PART_BUTTON_EDIT], 1);
    switch (scene->tabGroup.selected) {
    case MAKER_TAB_ASSEMBLY:
      if (gMakerAssemblyItem)
        SetControlVisibility(&scene->partButtons[PART_BUTTON_EDIT], 0);
      break;
    case MAKER_TAB_INFO:
      SetControlVisibility(&scene->partButtons[PART_BUTTON_EDIT], 0);
      break;
    }
    break;
  case MAKER_EDIT_2:
  default:
    return;
  }
}
