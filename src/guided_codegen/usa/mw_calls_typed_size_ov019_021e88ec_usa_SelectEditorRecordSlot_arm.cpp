#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern MemberCallbackRecord target_0220b5e0[], target_020bfc00;
int target_02030a34(u8 *, int, int), target_02030ad8(u8 *, int),
    target_022063dc(u8 *), target_02206698(u8 *);
void target_021fd4e8(u8 *), target_02039864(u8 *), target_0200ea20(u8 *, int),
    target_0200f144(u8 *, u8 *, int, int),
    target_02204278(u8 *, MemberCallbackRecord), target_021fab54(u8 *),
    target_021fccf0(u8 *), target_02005ba4(u8 *, int), target_02039d3c(u8 *);
}

extern "C" void ov019_021e88ec_usa_SelectEditorRecordSlot(u8 *editor,
                                                          u8 *widget) {
  if ((*(int *)(editor + 178028)) == widget[188])
    return;
  int empty = 0;
  switch ((*(int *)(editor + 177968))) {
  case 1:
    if (!target_02030a34(*(u8 **)(target_021cad24 + 0xb2c),
                         (*(int *)(editor + 178024)), widget[188]))
      empty = 1;
    break;
  case 64:
    if (!target_02030ad8(*(u8 **)(target_021cad24 + 0xb2c), widget[188]))
      empty = 1;
    break;
  }
  switch ((*(int *)(editor + 177968))) {
  case 1:
    if (target_022063dc(editor) && empty)
      return;
    break;
  case 64:
    if (target_02206698(editor) && empty)
      return;
    break;
  }
  (*(int *)(editor + 178028)) = widget[188];
  target_021fd4e8(editor);
  target_02039864(editor);
  target_0200ea20(editor + 0x15158, 1);
  target_0200f144(editor + 0x15158, widget, 8, 4);
  switch ((*(int *)(editor + 177968))) {
  case 1:
    if (!empty) {
      MemberCallbackRecord c = target_0220b5e0[99];
      c.encodedThisAdjustment -= 112;
      target_02204278(editor, c);
    } else
      target_02204278(editor, target_020bfc00);
    break;
  case 64:
    if (!empty) {
      MemberCallbackRecord c = target_0220b5e0[98];
      c.encodedThisAdjustment -= 112;
      target_02204278(editor, c);
    } else
      target_02204278(editor, target_020bfc00);
    break;
  }
  switch ((*(int *)(editor + 177968))) {
  case 1:
    target_021fab54(editor);
    break;
  case 64:
    target_021fccf0(editor);
    break;
  }
  target_02005ba4(editor + 0x29d8, 14);
  target_02039d3c(editor);
}
