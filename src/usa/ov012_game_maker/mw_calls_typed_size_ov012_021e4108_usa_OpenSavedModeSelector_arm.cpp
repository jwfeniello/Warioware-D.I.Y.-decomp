/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenGameLengthPicker ov012_021e4108_usa_OpenSavedModeSelector
#define SetControlVisibility target_0200ea20
#define str_Menu_GTH target_021ef1d0
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define str_GTHTime_NSCR target_021ef33c
#define PlaceDisplayObjectAt target_0200ef78
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
/* The length picker's background, loaded with the resources at
 * str_Menu_GTH into main BG0. */
extern u8 gSaveManagerHigh[], str_Menu_GTH[], str_GTHTime_NSCR[];
void SetControlVisibility(u8 *, int), JumpObjectMotionToForwardEnd(u8 *),
    SetMotionReverse(u8 *, int), PlaceDisplayObjectAt(u8 *, u8 *),
    SetRomDirectory(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int);
}
/* lengthWidgets[4] and [5]: probably the OK and back buttons. */
#define LENGTH_BUTTON_A 4
#define LENGTH_BUTTON_B 5

/* Length button of the assembly tab: hides the tabs and the other
 * panels, shows the length picker with its two buttons animating, sets
 * the choice from the game's length byte and puts the cursor on it, and
 * loads the picker's background into main BG0. */
extern "C" void OpenGameLengthPicker(MicrogameMaker *scene) {
  scene->base.control.flags &= ~MAKER_LOCKED;
  SetControlVisibility((u8 *)&scene->tabGroup, 0);
  SetControlVisibility((u8 *)&scene->artList, 0);
  SetControlVisibility((u8 *)&scene->infoList, 0);
  SetControlVisibility((u8 *)&scene->lengthPicker, 1);
  SetControlVisibility((u8 *)&scene->gameButtonList, 0);
  SetControlVisibility((u8 *)&scene->partPanel, 0);
  SetControlVisibility((u8 *)&scene->objectPanel, 0);
  scene->gameButtonList.flags |= MAKER_LOCKED;
  JumpObjectMotionToForwardEnd((u8 *)&scene->lengthWidgets[LENGTH_BUTTON_A]);
  SetMotionReverse((u8 *)&scene->lengthWidgets[LENGTH_BUTTON_A], 1);
  JumpObjectMotionToForwardEnd((u8 *)&scene->lengthWidgets[LENGTH_BUTTON_B]);
  SetMotionReverse((u8 *)&scene->lengthWidgets[LENGTH_BUTTON_B], 1);
  int mode = (*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET))[MAKER_GAME_LENGTH];
  scene->lengthChoice = mode;
  PlaceDisplayObjectAt((u8 *)&scene->lengthWidgets[LENGTH_CURSOR],
                  (u8 *)&scene->lengthWidgets[scene->lengthChoice]);
  SetRomDirectory(str_Menu_GTH);
  LoadScreenTilemap((u8 *)gBgLayers, str_GTHTime_NSCR, 0, 0);
}
