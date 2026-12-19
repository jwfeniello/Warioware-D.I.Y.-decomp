/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenShipDescriptionPage ov016_021e3dec_usa_OpenTextPreviewEditor
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define SlideCaseIn target_02042694
#define gShipFiles target_021e419c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define DrawPromptText target_02038bbc
#define JumpObjectMotionForward target_0200e4a4
#define ClearTopScreenTilemap target_02038c68
#define ResetKeyboardResult target_0203b330
#define SetKeyboardText target_0203b350
#define DrawCaseText target_020416b0
#define DrawCaseHeader target_0204128c
#define SetEntryPointFromTableB target_020423f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
/* SceneWidget's byte 0x2C as a bit field (ShipWidget.motionFlags): the
 * bit-field write compiles to the retail code. widgets[0]'s byte is
 * addressed from the scene in bytes; through the member the address is
 * computed differently. */
#define WIDGET0_MOTION_FLAGS (SHIP_OFFSET(base.widgets[0]) + 0x2C)
struct Flags {
  unsigned char active : 1;
};
extern "C" {
/* data_ov016_021e419c, the file name table; byte 0x7C holds the name
 * ShipHelp.NSCR (page tilemap 11). data_ov016_021e6108 is "Menu/Ship". */
extern u8 target_021e6108[], gShipFiles[];
extern unsigned char gMessageBank[];
extern SceneCallback gShipCallbacks[];
int GetMessageString(unsigned char *, int);
void SetRomDirectory(u8 *), LoadScreenTilemap(BgLayer *, u8 *, int, int),
    SetSceneControlsVisibility_021e2e78(ShipScreen *), DrawPromptText(ShipScreen *, CanvasSurface *, int),
    JumpObjectMotionForward(SceneWidget *), ClearTopScreenTilemap(ShipScreen *), SetControlVisibility(void *, int),
    ResetKeyboardResult(Keyboard *), SetKeyboardText(Keyboard *, char *),
    DrawCaseText(ShipCase *, char *, int), DrawCaseHeader(ShipCase *, ShipHeader *),
    SetEntryPointFromTableB(ShipCase *), SlideCaseIn(ShipCase *);
}
#define SHIP_FILE_HELP 0x7c

/* Opens the description page: sub BG0 instead of BG3, main BG2 on and BG3
 * off, ShipHelp.NSCR on main BG0, "Write a brief description." in the
 * window, the keyboard (OK SHIP_CB_KEYBOARD_OK, cancel
 * SHIP_CB_KEYBOARD_CANCEL, typing SHIP_CB_KEYBOARD_CHANGE) loaded with the
 * creation's description, and the package case with the description and
 * the creation's data, shown with SlideCaseIn. */
extern "C" void OpenShipDescriptionPage(ShipScreen *ship) {
  u8 *volatile *asset = (u8 *volatile *)(gShipFiles + SHIP_FILE_HELP);
  SetRomDirectory(target_021e6108);
  ((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers =
      (((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers & ~SCREEN_LAYER_BG3) | SCREEN_LAYER_BG0;
  ((volatile ScreenSettings *)gScreens)[SCREEN_MAIN].layers =
      (((volatile ScreenSettings *)gScreens)[SCREEN_MAIN].layers & ~SCREEN_LAYER_BG3) | SCREEN_LAYER_BG2;
  LoadScreenTilemap(gBgLayers, *asset, 0, 0);
  SetSceneControlsVisibility_021e2e78(ship);
  DrawPromptText(ship, &ship->windowImage, GetMessageString(gMessageBank, SHIP_MSG_DESCRIPTION));
  JumpObjectMotionForward(&ship->base.widgets[0]);
  ((Flags *)((u8 *)ship + WIDGET0_MOTION_FLAGS))->active = 1;
  ClearTopScreenTilemap(ship);
  SHIP_SET_CALLBACK(ship->keyboard.onConfirm, SHIP_CB_KEYBOARD_OK);
  SHIP_SET_CALLBACK(ship->keyboard.onCancel, SHIP_CB_KEYBOARD_CANCEL);
  SHIP_SET_CALLBACK(ship->keyboard.onChange, SHIP_CB_KEYBOARD_CHANGE);
  SetControlVisibility(&ship->keyboard, 1);
  ResetKeyboardResult(&ship->keyboard);
  ShipHeader *data = ship->creation;
  if (data) {
    data->descriptionEnd = 0;
    SetKeyboardText(&ship->keyboard, data->description);
  }
  SetControlVisibility(&ship->packageCase, 1);
  data = ship->creation;
  data->descriptionEnd = 0;
  DrawCaseText(&ship->packageCase, data->description, 1);
  DrawCaseHeader(&ship->packageCase, ship->creation);
  SetEntryPointFromTableB(&ship->packageCase);
  SlideCaseIn(&ship->packageCase);
}
