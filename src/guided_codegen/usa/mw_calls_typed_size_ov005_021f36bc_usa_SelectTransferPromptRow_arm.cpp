/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferPromptRow ov005_021f36bc_usa_SelectTransferPromptRow
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveTransferPromptCursor target_022026f8
#define ShowTransferRecordMessage target_021f5544
#define SetControlVisibility target_0200ea20
#define SetTransferWidgetAnimations target_022025a8
#define SetTransferRecordActionButtons target_021f5a68
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Store {
  u8 pad[0xf64];
  u8 list[0xb10];
};
extern "C" {
extern Store *target_021a2b90;
extern CB target_02204fa0[];
void UpdateTransferChoiceWidgets(u8 *, void *, int, int), SetSpriteAnimationIndex(void *, short),
    ShowTransferRecordMessage(u8 *, int, CB), SetControlVisibility(void *, int),
    SetTransferWidgetAnimations(u8 *, int), MoveTransferPromptCursor(u8 *, void *, int),
    SetTransferRecordActionButtons(u8 *, int);
}

extern "C" void SelectTransferPromptRow(u8 *s, void *w) {
  u8 *p = target_021a2b90->list;
  int row = *(volatile int *)(p + 0x2c);
  for (int i = 0; i < 3; ++i) {
    if (w == &((Widget *)(s + 0x187e4))[i]) {
      row = i;
      break;
    }
  }
  if (*(int *)(p + 0x2c) == row)
    return;
  *(int *)(p + 0x2c) = row;
  UpdateTransferChoiceWidgets(s, w, 1, 1);
  MoveTransferPromptCursor(s, w, 3);
  SetSpriteAnimationIndex(s + 0x1914c, s[0x25dd] ? 94 : 93);
  *(int *)(s + 0x19178) = 1;
  s[0x25dd] = !s[0x25dd];
}
