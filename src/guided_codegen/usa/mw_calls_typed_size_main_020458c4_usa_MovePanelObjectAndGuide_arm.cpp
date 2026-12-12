/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MovePanelObjectAndGuide main_020458c4_usa_MovePanelObjectAndGuide
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlPositionAndRefresh target_0200ef44
#define GetAbsoluteY target_0200eeec
#define LinearInterpolate target_0200c4b8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020c210c[];
int GetAbsoluteY(u8 *), LinearInterpolate(int, int, int, int, int);
void MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), SetControlPositionAndRefresh(u8 *, int, int);
}

template <class A0, class A1, class A2, class A3, class A4>
inline void moveGuide(const A0 &widget, A1 x, const A2 &y, const A3 &duration,
                                const A4 &mode) {
  MoveWidgetToAbsolutePositionAlt(widget, x, y, duration, mode);
}

extern "C" int MovePanelObjectAndGuide(
    u8 *panel, u8 *object, short x, short y, unsigned short duration, u8 mode) {
  if (!object)
    return 0;
  if (x != (short)(*(short *)(object + 0x14) + *(short *)(object + 0x38)) ||
      y != GetAbsoluteY(object)) {
    short guide = object == panel + 0x1a8
                      ? (short)LinearInterpolate(y, -80, 74, -3, 9)
                      : -1;
    if (duration) {
      MoveWidgetToAbsolutePositionAlt(object, x, y, duration, mode);
      *(MemberCallbackRecord *)(object + 0xb4) = target_020c210c[5];
      if (guide != -1) {
        moveGuide(panel + 0x560, 0, guide, duration, mode);
        *(MemberCallbackRecord *)(panel + 0x614) = target_020c210c[1];
      }
      return 1;
    }
    SetControlPositionAndRefresh(object, x, y);
    if (guide != -1)
      SetControlPositionAndRefresh(panel + 0x560, 0, guide);
    return 0;
  }
  return 0;
}