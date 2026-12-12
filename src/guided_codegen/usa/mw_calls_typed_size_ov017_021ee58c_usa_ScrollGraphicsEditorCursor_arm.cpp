/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollGraphicsEditorCursor ov017_021ee58c_usa_ScrollGraphicsEditorCursor
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2bcc, target_021a2c94;
extern MemberCallbackRecord target_020bfc00;
void SetControlVisibility(u8 *, int);
}

extern "C" void ScrollGraphicsEditorCursor(u8 *s) {
  if (s[0x1cd9c]) {
    (*(short *)(s + 0x1cc58)) = 0;
    (*(short *)(s + 0x1cc5a)) = 0;
  } else if (target_021a2c94 == 1) {
    if (s[0x1cda9]) {
      u8 *obj =
          *(u8 **)(target_021cad24 + 0xb2c) + 0xb104 + target_021a2bcc * 136;
      (*(short *)(s + 0x1cc58)) = *(signed char *)(obj + 133);
      (*(short *)(s + 0x1cc5a)) = *(signed char *)(obj + 134);
    } else if (s[0x1cda8]) {
      (*(short *)(s + 0x1cc58)) = 0;
      (*(short *)(s + 0x1cc5a)) = 0;
    } else {
      (*(short *)(s + 0x1cc58)) = (*(short *)(s + 0x114a0)) - 128;
      (*(short *)(s + 0x1cc5a)) = (*(short *)(s + 0x114a2)) - 96;
    }
  } else {
    (*(short *)(s + 0x1cc58)) = 0;
    (*(short *)(s + 0x1cc5a)) = 0;
  }
  (*(short *)(s + 0x1cac4)) =
      (*(int *)(s + 0x1dd44)) + 128 +
      ((*(int *)(s + 0x1dd98)) *
       (((*(int *)(s + 0x1dd54)) / 2 + ((*(short *)(s + 0x1cc34)) - 128)) -
        (*(int *)(s + 0x1dd64)))) /
          4096;
  (*(short *)(s + 0x1cac6)) =
      (*(int *)(s + 0x1dd48)) + 96 +
      ((*(int *)(s + 0x1dd98)) *
       (((*(int *)(s + 0x1dd58)) / 2 + ((*(short *)(s + 0x1cc36)) - 96)) -
        (*(int *)(s + 0x1dd68)))) /
          4096;
  (*(short *)(s + 0x1cc36))--;
  if ((short)((*(short *)(s + 0x1cc36)) - (96 - (*(int *)(s + 0x1dd58)) / 2)) >
      -96)
    return;
  *(MemberCallbackRecord *)(s + 0x1cc7c) = target_020bfc00;
  SetControlVisibility(s + 0x1cab0, 0);
  SetControlVisibility(s + 0x1cc20, 0);
}
