/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepShipTruckBackground ov016_021e162c_usa_call
#define StepShipFinaleBackground ov016_021e1d2c_usa_call
#define StepShippedMessage ov016_021e25b4_usa_call
#define SetShipLiftMotion ov016_021e2c14_usa_call
#define ShakeShipTruckPart ov016_021e2cb0_usa_call
#define HideShipLists ov016_021e2e78_usa_call
#define GetShipLogoPalette ov016_021e38b8_usa_body
#define SetControlVisibility target_0200ea20
#define PushShownMotionKeyframe target_0200d75c
#define CopyWholeTilemap target_02008fac
#define ClearMotion target_0200d814
#define gTouchInput target_020c97d8
#define WasTouchPressed target_020059d8
#define CloseShippedMessage target_021e25f0
/* NAMES END */
#include "wwdiy/ship_screen.h"
#include "wwdiy/widget.h"

extern "C" {
extern unsigned char gTouchInput[];
void CopyWholeTilemap(BgLayer *, int, BgLayer *);
int WasTouchPressed(void *);
void CloseShippedMessage(ShipScreen *ship, ShipWidget *timer);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation, short x,
                             short y, int curve);
void SetControlVisibility(void *, int);
}

#define MESSAGE_FRAMES (30 * 0x1000)  /* timer ticks before a touch closes the message */

/* Runs at each keyframe of the timer while the finished package leaves on
 * its lift: swaps the background of both screens between its two
 * frames. */
extern "C" void StepShipTruckBackground(ShipScreen *ship) {
  int frame = ++ship->animationStep & 1;
  CopyWholeTilemap(&gSubBg0, 0, &ship->tilemaps[SHIP_TILEMAP_TCT2 + frame]);
  CopyWholeTilemap(gBgLayers, 0, &ship->tilemaps[SHIP_TILEMAP_TCB2 + frame]);
}

/* The same for the sub screen's BG2 during the last part of the animation,
 * between ShipFin0.NSCR and ShipFin1.NSCR. */
extern "C" void StepShipFinaleBackground(ShipScreen *ship) {
  ++ship->animationStep;
  CopyWholeTilemap(&gSubBg2, 0, &ship->tilemaps[SHIP_TILEMAP_FIN0 + (ship->animationStep & 1)]);
}

/* Step of the timer while the shipped message is shown: after half a
 * second a touch closes it. */
extern "C" void StepShippedMessage(ShipScreen *ship, ShipWidget *timer) {
  if (WasTouchPressed(gTouchInput)) {
    if (timer->timer >= MESSAGE_FRAMES)
      CloseShippedMessage(ship, timer);
  }
}

/* Gives a list the lift's motion: half a second a screen height lower,
 * half a second up to its place, then 20 frames at rest. */
extern "C" void SetShipLiftMotion(ShipScreen *, ShipList *list) {
  ClearMotion(WIDGET_MOTION(list));
  PushShownMotionKeyframe(WIDGET_MOTION(list), 0, -1, 0, 192, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(WIDGET_MOTION(list), 30, -1, 0, 192, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(WIDGET_MOTION(list), 60, -1, 0, 0, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(list), 80, -1, 0, 0, MOTION_CURVE_HOLD);
}

/* Makes a part of the truck shake with its engine: one pixel down and up
 * again every 8 frames, for ever. */
extern "C" void ShakeShipTruckPart(ShipScreen *, ShipSprite *truckPart) {
  ClearMotion(WIDGET_MOTION(truckPart));
  PushShownMotionKeyframe(WIDGET_MOTION(truckPart), 0, -1, 0, 0, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(truckPart), 4, -1, 0, 1, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(truckPart), 8, -1, 0, 0, MOTION_CURVE_HOLD);
  truckPart->motionFlags |= MOTION_LOOP;
}

/* Hides every list of the screen, the keyboard and the widget
 * base.widgets[0]; each page then shows the ones it uses. */
extern "C" void HideShipLists(ShipScreen *ship) {
  SetControlVisibility(&ship->colorList, 0);
  SetControlVisibility(&ship->shapeList, 0);
  SetControlVisibility(&ship->logoList, 0);
  SetControlVisibility(&ship->lockList, 0);
  SetControlVisibility(&ship->navList, 0);
  SetControlVisibility(&ship->previewList, 0);
  SetControlVisibility(&ship->finaleList, 0);
  SetControlVisibility(&ship->list8A58, 0);
  SetControlVisibility(&ship->base.widgets[0], 0);
  SetControlVisibility(&ship->keyboard, 0);
}

/* The palette the logo is drawn with: its colour, or 6 or 7 when that is
 * the package's own colour and would not show. */
extern "C" unsigned short GetShipLogoPalette(ShipScreen *ship) {
  int logoColor = ship->logoColor;
  int color = ship->color;
  unsigned short palette = logoColor;
  if (color == logoColor) {
    switch (color) {
      case 0:
      case 1:
      case 3:
      case 6:
        palette = 7;
        break;
      default:
        palette = 6;
        break;
    }
  }
  return palette;
}
