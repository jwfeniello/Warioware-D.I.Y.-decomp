/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWidgetCallbacks ov002_021e9ab0_usa_ResetWidgetCallbacks
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 spare : 7, hidden : 1;
};
extern "C" {
extern MemberCallbackRecord gNoCallback;
void SetControlVisibility(u8 *, int);
void SetAnimationCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void
ResetWidgetCallbacks(void *, u8 *widget, int active,
                                        MemberCallbackRecord callback) {
  if (active)
    SetControlVisibility(widget, 1);
  ((Flags *)(widget + 32))->hidden = !active;
  *(MemberCallbackRecord *)(widget + 172) = gNoCallback;
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback;
  SetAnimationCallback(widget, active, callback);
}
