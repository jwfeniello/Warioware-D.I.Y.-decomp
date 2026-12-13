/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveBalloonControl main_020458c4_usa_MovePanelObjectAndGuide
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gBalloonCallbacks target_020c210c
#define SetControlPositionAndRefresh target_0200ef44
#define GetAbsoluteY target_0200eeec
#define LinearInterpolate target_0200c4b8
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
/* The balloon's callback table: [1] the balloon list's end of movement,
 * [5] a moved object's. */
extern SceneCallback gBalloonCallbacks[];
int GetAbsoluteY(void *), LinearInterpolate(int, int, int, int, int);
void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int), SetControlPositionAndRefresh(void *, int, int);
}

/* MoveWidgetToAbsolutePositionAlt for the balloon list. The arguments
 * passed by reference through this template give the retail register
 * use; a direct call compiles differently. */
template <class A0, class A1, class A2, class A3, class A4>
inline void moveGuide(const A0 &widget, A1 x, const A2 &y, const A3 &duration,
                                const A4 &mode) {
  MoveWidgetToAbsolutePositionAlt(widget, x, y, duration, mode);
}

/* Moves one of the tutorial balloon's controls (MenuSprite view: x and the
 * motion's x) to (x, y): over `duration` frames with motion `mode`, or at
 * once when duration is 0. When the control is the panel, the balloon
 * list follows to the y that goes with the panel's. Returns 1 when a
 * timed move started; 0 when the control is already there, null, or moved
 * at once. */
extern "C" int MoveBalloonControl(
    TutorialBalloon *balloon, MenuSprite *object, short x, short y, unsigned short duration, u8 mode) {
  if (!object)
    return 0;
  if (x != (short)(object->x + object->motionX) ||
      y != GetAbsoluteY(object)) {
    short guide = (void *)object == &balloon->panel
                      ? (short)LinearInterpolate(y, BALLOON_PANEL_Y_MIN, BALLOON_PANEL_Y_MAX,
                                                 BALLOON_Y_MIN, BALLOON_Y_MAX)
                      : -1;
    if (duration) {
      MoveWidgetToAbsolutePositionAlt(object, x, y, duration, mode);
      object->done = gBalloonCallbacks[5];
      if (guide != -1) {
        moveGuide(&balloon->balloon, 0, guide, duration, mode);
        balloon->balloon.done = gBalloonCallbacks[1];
      }
      return 1;
    }
    SetControlPositionAndRefresh(object, x, y);
    if (guide != -1)
      SetControlPositionAndRefresh(&balloon->balloon, 0, guide);
    return 0;
  }
  return 0;
}
