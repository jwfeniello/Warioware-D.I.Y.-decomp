/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShipNext ov016_021e0c18_usa_CommitSceneRecordSelections
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define SlideShipList target_021e2a0c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define GetKeyboardText target_0203b3d0
#define SlideCaseOut target_02042710
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gShipCallbacks[];
void ActivateButtonAndPlaySound(ShipScreen *, ShipSprite *, int, int, int), SetAnimationActive(void *, int),
    RestartControlAnimation(SceneList *, int), SlideCaseOut(ShipCase *),
    ShowControlWithParams(SceneFade *, int, int, int, int);
}
extern "C" {
void SlideShipList(ShipScreen *, ShipList *, int), ComputeRecordChecksum(ShipHeader *),
    ComputeSaveRecordChecksum(ShipHeader *), GetKeyboardText(Keyboard *, char *);
}

/* The next button and the keyboard's OK (SHIP_CB_KEYBOARD_OK): locks the
 * screen, stores the page's choices in the creation's header (those not
 * -1) and goes on. Package and logo pages: the control runs 8 frames and
 * its `done` opens the next page (the package page also disables the quit
 * button). Lock page: the preview slides away (SHIP_CB_ZOOM_IN when it
 * ends), the checksums are updated and the screen fades to the
 * description page. Description page: writes the typed description and
 * fades out to the shop (SHIP_CB_GO_TO_SHOP). */
extern "C" void PressShipNext(ShipScreen *ship,
                                            ShipSprite *button) {
  ship->base.control.flags |= SCENE_CONTROL_LOCKED;
  switch (ship->page) {
  case SHIP_PAGE_PACKAGE:
    ActivateButtonAndPlaySound(ship, button, 0, 1, 0);
    if (ship->creation) {
      if (ship->color >= 0)
        ship->creation->color = ship->color;
      if (ship->shape >= 0)
        ship->creation->shape = ship->shape;
    }
    ship->nextPage = SHIP_PAGE_LOGO;
    SetAnimationActive(&ship->navButtons[SHIP_NAV_QUIT], 0);
    SetAnimationActive(&ship->base.widgets[0], 0);
    RestartControlAnimation(&ship->base.control, 8);
    SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_NEXT_TO_LOGO);
    break;
  case SHIP_PAGE_LOGO:
    ActivateButtonAndPlaySound(ship, button, 0, 1, 0);
    if (ship->creation) {
      if (ship->logoColor >= 0)
        ship->creation->logoColor = ship->logoColor;
      if (ship->logoStyle >= 0)
        ship->creation->logoStyle = ship->logoStyle;
    }
    ship->nextPage = SHIP_PAGE_LOCK;
    SetAnimationActive(&ship->base.widgets[0], 0);
    RestartControlAnimation(&ship->base.control, 8);
    SHIP_SET_CALLBACK(ship->base.control.done, SHIP_CB_NEXT_TO_LOCK);
    break;
  case SHIP_PAGE_LOCK:
    ActivateButtonAndPlaySound(ship, button, 0, 1, 0);
    if (ship->creation) {
      if (ship->lock >= 0)
        ship->creation->lock = ship->lock;
    }
    ship->nextPage = SHIP_PAGE_DESCRIPTION;
    SlideShipList(ship, &ship->previewList, 0);
    SHIP_SET_CALLBACK(ship->previewList.done, SHIP_CB_ZOOM_IN);
    ship->fade.engines = 16;
    ShowControlWithParams(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 8, 1);
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_OPEN_PAGE_NEXT);
    ComputeRecordChecksum(ship->creation);
    ComputeSaveRecordChecksum(ship->creation);
    break;
  case SHIP_PAGE_DESCRIPTION:
    if (ship->creation) {
      ShipHeader *header = ship->creation;
      header->descriptionEnd = 0;
      GetKeyboardText(&ship->keyboard, header->description);
    }
    ship->fade.engines = 48;
    ShowControlWithParams(&ship->fade, SCENE_FADE_OUT, SHIP_FADE_FRAMES, 1, 1);
    SHIP_SET_CALLBACK(ship->fade.done, SHIP_CB_GO_TO_SHOP);
    break;
  }
}
