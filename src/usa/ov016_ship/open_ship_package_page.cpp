#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_graphics.h"
typedef unsigned char u8;
struct Flags {
    u8 active : 1;
};
extern "C" {
extern u8 target_021e6108[];      /* "Menu/Ship" */
extern char *target_021e41ec[12]; /* the page tilemap names */
extern short target_021e41a0[];   /* the colour row's height for each kind */
extern int gEditLock;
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
void SelectShipColor(ShipScreen *, int);
void SelectShipShape(ShipScreen *, int);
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
#define SHIP_PAGE_TILEMAP_PACKAGE 3     /* + gShipKind */

/* Opens the package page, "Select the cartridge shape and color." ("Select
 * the book color." for a comic, which has no shapes): background, prompt,
 * navigation buttons and the colour and shape rows with the current choices
 * marked. */
extern "C" void OpenShipPackagePage(ShipScreen *ship) {
  SetRomDirectory(target_021e6108);
  gScreens[SCREEN_SUB].layers = (gScreens[SCREEN_SUB].layers & ~SCREEN_LAYER_BG0) | SCREEN_LAYER_BG3;
  gScreens[SCREEN_MAIN].layers = gScreens[SCREEN_MAIN].layers | SCREEN_LAYER_BG2;
  LoadScreenTilemap(gBgLayers, target_021e41ec[SHIP_PAGE_TILEMAP_PACKAGE + gShipKind], 0, 0);
  HideShipLists(ship);
  DrawPromptText(ship, &ship->windowImage, GetMessageString(gMessageBank, SHIP_MSG_PACKAGE + gShipKind));
  SetControlVisibility(&ship->base.widgets[0], 1);
  JumpObjectMotionToForwardEnd(&ship->base.widgets[0]);
  WIDGET0_FLAGS(ship)->active = 1;
  MapTitleTextToMainBg2(ship);
  SetControlVisibility(&ship->previewList, 1);
  SetWidgetListVisibility(&ship->previewList, 0);
  SetControlVisibility(&ship->preview[3], 1);
  SetControlVisibility(&ship->navList, 1);
  for (int i = 0; i < SHIP_NAV_BUTTONS; i++) {
    int shown = i != SHIP_NAV_BACK;
    SetControlVisibility(&ship->navButtons[i], shown);
    SetMotionReverse(&ship->navButtons[i], shown);
  }
  SetControlVisibility(&ship->navButtons[SHIP_NAV_QUIT], gEditLock != SHIP_EDIT_LESSON);
  SetControlVisibility(&ship->colorList, 1);
  ship->colorList.y = target_021e41a0[gShipKind];
  for (int i = 0; i < SHIP_COLORS; i++)
    SET_CALLBACK(ship->colors[i].press, SHIP_CB_COLOR_PRESS);
  SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 0);
  SetControlVisibility(&ship->shapeList, gShipKind != SHIP_KIND_COMIC);
  SetControlVisibility(&ship->shapes[SHIP_SHAPE_CURSOR], 0);
  SetControlVisibility(&ship->shapes[SHIP_SHAPE_CURSOR - 1], 0);
  SelectShipColor(ship, ship->color);
  SelectShipShape(ship, ship->shape);
}
