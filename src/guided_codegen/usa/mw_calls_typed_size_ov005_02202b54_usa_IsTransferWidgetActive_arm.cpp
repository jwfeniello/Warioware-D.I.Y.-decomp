/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferWidgetActive ov005_02202b54_usa_IsTransferWidgetActive
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 a : 3, active : 1, b : 4;
};

extern "C" int IsTransferWidgetActive(u8 *s) {
  MemberCallbackRecord cb = *(MemberCallbackRecord *)(s + 0x1f8);
  if (cb.functionAddress)
    return 0;
  return ((Flags *)(s + 0x1bc))->active ? 1 : 0;
}
