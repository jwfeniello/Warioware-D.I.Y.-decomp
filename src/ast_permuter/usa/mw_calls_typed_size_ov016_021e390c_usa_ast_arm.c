/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenShipLockPage ov016_021e390c_usa_ast
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define FillTilemapSequence target_02009770
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define SetWidgetListVisibility target_020116a4
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define SetSceneControlsVisibility_021e2e78 target_021e2e78
#define SelectShipLock target_021e3aa0
/* NAMES END */
#include "wwdiy/ship_screen.h"

/* data_021a0b0c: gBgLayers[3], main BG3. */
extern BgLayer target_021a0b0c;
extern unsigned char gMessageBank[];
char *GetMessageString(unsigned char *, int);
void FillTilemapSequence(BgLayer *, unsigned int, int, unsigned short, unsigned int, unsigned int);
void CloseControlIfOpen(void *);
void SetControlVisibility(void *, int);
void SetAnimationActive(void *, int);
void SetWidgetListVisibility(void *, int);
void DrawPromptText(ShipScreen *, CanvasSurface *, char *);
void ClearTopScreenTilemap(ShipScreen *);
void SetSceneControlsVisibility_021e2e78(ShipScreen *);
void SelectShipLock(ShipScreen *, int);

/* Opens the import setting page: sub BG3 instead of BG0, main BG2 and BG3
 * on, the help text area mapped on main BG3 (24 x 3 tiles at (4, 16) from
 * character 0x358, palette 13), "Select an Import Setting." in the window,
 * the package preview with shape, logo and lock mark, the back and next
 * buttons (not the first), the lock row, and the current setting. The loop
 * keeps the shape (navButtons addressed in bytes, set in two steps) that
 * compiles to the retail register use. */
void OpenShipLockPage(ShipScreen *ship)
{
  unsigned char *buttons;
  int offset;
  int i;
  int enabled;
  gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~SCREEN_LAYER_BG0) | SCREEN_LAYER_BG3;
  gScreens[SCREEN_MAIN].layers = gScreens[SCREEN_MAIN].layers | (SCREEN_LAYER_BG2 | SCREEN_LAYER_BG3);
  FillTilemapSequence(&target_021a0b0c, 4U, 0x10, 0xD358U, 0x18U, 3U);
  SetSceneControlsVisibility_021e2e78(ship);
  DrawPromptText(ship, &ship->windowImage, GetMessageString(gMessageBank, SHIP_MSG_IMPORT_SETTING));
  CloseControlIfOpen(&ship->base.widgets[0]);
  ((ShipWidget *)&ship->base.widgets[0])->motionFlags = (((ShipWidget *)&ship->base.widgets[0])->motionFlags & (~1)) | 1;
  ClearTopScreenTilemap(ship);
  SetControlVisibility(&ship->previewList, 1);
  SetWidgetListVisibility(&ship->previewList, 0);
  SetControlVisibility(&ship->preview[3], 1);
  SetControlVisibility(&ship->preview[4], 1);
  SetControlVisibility(&ship->preview[5], 1);
  SetControlVisibility(&ship->navList, 1);
  i = 0;
  buttons = (unsigned char *)ship;
  buttons = buttons + SHIP_OFFSET(navButtons);
  do
  {
    offset = i;
    offset = offset * SHIP_SPRITE_SIZE;
    if (i != SHIP_NAV_QUIT)
    {
      enabled = 1;
    }
    else
    {
      enabled = 0;
    }
    SetControlVisibility(buttons + offset, enabled);
    SetAnimationActive(buttons + offset, enabled);
    i += 1;
  }
  while (i < SHIP_NAV_BUTTONS);
  SetControlVisibility(&ship->lockList, 1);
  SetControlVisibility(&ship->locks[SHIP_LOCK_CURSOR], 0);
  SelectShipLock(ship, ship->lock);
}
