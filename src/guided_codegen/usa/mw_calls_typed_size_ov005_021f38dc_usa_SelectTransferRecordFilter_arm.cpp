/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferRecordFilter ov005_021f38dc_usa_SelectTransferRecordFilter
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowTransferRecordMessage target_021f5544
#define SetControlVisibility target_0200ea20
#define SetTransferWidgetAnimations target_022025a8
#define MoveTransferPromptCursor target_022026f8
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
extern "C" void target_021f3d1c(u8 *, int, int, int);

extern "C" void SelectTransferRecordFilter(u8 *s, void *w) {
  u8 *p = target_021a2b90->list;
  int old = *(int *)(p + 0x30);
  for (int i = 0; i < 2; ++i) {
    if (w == &((Widget *)(s + 0x11eac))[i]) {
      *(int *)(p + 0x30) = i;
      break;
    }
  }
  if (w && old == *(int *)(p + 0x30))
    return;
  for (int i = 0; i < 2; ++i)
    UpdateTransferChoiceWidgets(s, &((Widget *)(s + 0x11eac))[i], 0, 1);
  if (w) {
    UpdateTransferChoiceWidgets(s, w, 1, 1);
    int mode = *(int *)(p + 0);
    *(int *)(p + 0) = 3;
    target_021f3d1c(s, mode, 0, 1);
  }
}
