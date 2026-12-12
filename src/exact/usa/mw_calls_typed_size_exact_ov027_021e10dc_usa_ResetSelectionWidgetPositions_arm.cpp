/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSelectionWidgetPositions ov027_021e10dc_usa_ResetSelectionWidgetPositions
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gNoCallback target_020bfc00
#define SetEntryAnimation target_02011960
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern const short target_021e3368[], target_021e3468[];
void SetEntryAnimation(u8 *, int, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int);
}

extern "C" void ResetSelectionWidgetPositions(u8 *s, u8 *w) {
  *(MemberCallbackRecord *)(w + 180) = gNoCallback;
  SetEntryAnimation(s + 0x2c48, 0, *(int *)(s + 0xd160) * 2);
  MoveWidgetToAbsolutePositionAlt(s + 0x2c48, target_021e3368[97], target_021e3368[98], 0, 4);
  MoveWidgetToAbsolutePositionAlt(s + 0x2db8, target_021e3468[1], target_021e3468[2], 0, 4);
}