/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollCase main_02040d04_usa_ApplyLayerScrollAndClip
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* The window rectangles after ScreenSettings.bgScroll (0xD4; not named in
 * wwdiy/scene.h). */
struct Rectangle {
  int left, top, right, bottom;
};
struct ScreenWindows {
  Rectangle clip[2];
};
#define SUB_WINDOWS ((ScreenWindows *)((u8 *)&screens[SCREEN_SUB] + 0xD4))
extern "C" {
int GetDisplayObjectX(void *), GetDisplayObjectY(void *);
}

/* For a case on the sub engine, makes its BG (layer bits 0-1) visible and
 * scrolls it to the control's position, then
 * puts the left edge of the case's clip window at the control's motion x,
 * clamped to [clipLeft, clipRight - 1]; the window spans to clipRight,
 * clipTop and clipBottom. */
extern "C" void ScrollCase(CreationCase *box, MenuSprite *control) {
  ScreenSettings *screens = gScreens;
  unsigned layer = box->layer;
  if (!(layer & GRAPHICS_SUB_ENGINE))
    return;
  switch (layer & CASE_LAYER_BG_MASK) {
  case 0:
    screens[SCREEN_SUB].layers |= 1;
    screens[SCREEN_SUB].bgScroll[0][0] = -GetDisplayObjectX(control);
    screens[SCREEN_SUB].bgScroll[0][1] = -GetDisplayObjectY(control);
    break;
  case 1:
    screens[SCREEN_SUB].layers |= 2;
    screens[SCREEN_SUB].bgScroll[1][0] = -GetDisplayObjectX(control);
    screens[SCREEN_SUB].bgScroll[1][1] = -GetDisplayObjectY(control);
    break;
  case 2:
    screens[SCREEN_SUB].layers |= 4;
    screens[SCREEN_SUB].bgScroll[2][0] = -GetDisplayObjectX(control);
    screens[SCREEN_SUB].bgScroll[2][1] = -GetDisplayObjectY(control);
    break;
  case 3:
    screens[SCREEN_SUB].layers |= 8;
    screens[SCREEN_SUB].bgScroll[3][0] = -GetDisplayObjectX(control);
    screens[SCREEN_SUB].bgScroll[3][1] = -GetDisplayObjectY(control);
    break;
  }
  int x = control->motionX;
  int high = box->clipRight - 1;
  int low = box->clipLeft;
  if (x < low)
    x = low;
  if (x > high)
    x = high;
  switch (box->clipWindow) {
  case CASE_CLIP_WINDOW_0:
    SUB_WINDOWS->clip[0].left = x;
    SUB_WINDOWS->clip[0].right = box->clipRight;
    SUB_WINDOWS->clip[0].top = box->clipTop;
    SUB_WINDOWS->clip[0].bottom = box->clipBottom;
    break;
  case CASE_CLIP_WINDOW_1:
    SUB_WINDOWS->clip[1].left = x;
    SUB_WINDOWS->clip[1].right = box->clipRight;
    SUB_WINDOWS->clip[1].top = box->clipTop;
    SUB_WINDOWS->clip[1].bottom = box->clipBottom;
    break;
  }
}
