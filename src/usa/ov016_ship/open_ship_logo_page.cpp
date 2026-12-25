#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_graphics.h"
typedef unsigned char u8;
struct Flags {
    u8 active : 1;
};
extern "C" {
extern u8 target_021e6108[];      /* "Menu/Ship" */
extern char *target_021e41ec[12]; /* the page tilemap names */
extern u8 gMessageBank[];
extern int gShipKind;
void SetRomDirectory(u8 *);
void LoadScreenTilemap(BgLayer *, const char *, int, int);
void HideShipLists(ShipScreen *);
void DrawPromptText(ShipScreen *, CanvasSurface *, int);
void MapTitleTextToMainBg2(ShipScreen *);
void SetControlVisibility(void *, int);
void SetWidgetListVisibility(void *, int);
void SetMotionReverse(void *, int);
void JumpObjectMotionToForwardEnd(void *);
void SelectShipLogoColor(ShipScreen *, int);
void SelectShipLogoStyle(ShipScreen *, int);
}
struct StepBase { u8 data[0x38]; };
struct StepControl { int vtable; };
typedef void (StepControl::*ControlStep)();
struct ShipSteps : StepBase, StepControl {};
typedef void (ShipSteps::*ShipStep)();
extern "C" ShipStep gShipCallbacks[65];
/* Stores an entry of gShipCallbacks, a step of the whole scene, as a step of
 * its control. */
#define SET_CALLBACK(field, index) (*(ControlStep *)&(field) = static_cast<ControlStep>(gShipCallbacks[index]))
/* widgets[0]'s motionFlags (0x2C), addressed from the scene in bytes:
 * through the member the address is computed differently. */
#define WIDGET0_FLAGS(ship) ((Flags *)((u8 *)(ship) + SHIP_OFFSET(base.widgets[0]) + 0x2C))
#define SHIP_PAGE_TILEMAP_LOGO 6     /* + gShipKind */

/* Opens the logo page, "Select the color and style of the logo." ("Select
 * the shape and color of the label." for a record): as the package page,
 * with the colour row choosing the logo's colour and the logo styles below
 * it. */
extern "C" void OpenShipLogoPage(ShipScreen *ship) {
  SetRomDirectory(target_021e6108);
  gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~SCREEN_LAYER_BG0) | SCREEN_LAYER_BG3;
  gScreens[SCREEN_MAIN].layers = (gScreens[SCREEN_MAIN].layers & ~SCREEN_LAYER_BG3) | SCREEN_LAYER_BG2;
  LoadScreenTilemap(gBgLayers, target_021e41ec[SHIP_PAGE_TILEMAP_LOGO + gShipKind], 0, 0);
  HideShipLists(ship);
  DrawPromptText(ship, &ship->windowImage, GetMessageString(gMessageBank, SHIP_MSG_LOGO + gShipKind));
  JumpObjectMotionToForwardEnd(&ship->base.widgets[0]);
  WIDGET0_FLAGS(ship)->active = 1;
  MapTitleTextToMainBg2(ship);
  SetControlVisibility(&ship->previewList, 1);
  SetWidgetListVisibility(&ship->previewList, 0);
  SetControlVisibility(&ship->preview[3], 1);
  SetControlVisibility(&ship->preview[4], 1);
  SetControlVisibility(&ship->navList, 1);
  for (int i = 0; i < SHIP_NAV_BUTTONS; i++) {
    int shown = i != SHIP_NAV_QUIT;
    SetControlVisibility(&ship->navButtons[i], shown);
    SetMotionReverse(&ship->navButtons[i], shown);
  }
  SetControlVisibility(&ship->colorList, 1);
  ship->colorList.y = 0;
  for (int i = 0; i < SHIP_COLORS; i++)
    SET_CALLBACK(ship->colors[i].press, SHIP_CB_LOGO_COLOR_PRESS);
  SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 0);
  SetControlVisibility(&ship->logoList, 1);
  SetControlVisibility(&ship->logos[SHIP_LOGO_CURSOR], 0);
  SelectShipLogoColor(ship, ship->logoColor);
  SelectShipLogoStyle(ship, ship->logoStyle);
}
