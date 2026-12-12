/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedTransferItemPrompt ov005_021f355c_usa_OpenSelectedTransferItemPrompt
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define UpdateTransferChoiceWidgets target_02201a5c
#define ShowTransferRecordMessage target_021f5544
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
struct Flags {
  u8 pad[0xafc];
  u8 flag;
};
static inline u8 flagAt(u8 *p, int i) {
  Flags *q = (Flags *)(p + i);
  return q->flag;
}

extern "C" void OpenSelectedTransferItemPrompt(u8 *s,
                                                                  void *w) {
  u8 *p = target_021a2b90->list;
  u8 active = 0;
  switch (*(int *)p) {
  case 2:
    active = (p + *(int *)(p + 0x30))[0xafc];
    break;
  case 0:
    active = p[0x668];
    break;
  case 1:
    active = p[0x720];
    break;
  }
  if (active) {
    UpdateTransferChoiceWidgets(s, w, 1, 1);
    *(int *)(p + 0x2c) = *(int *)(p + 0x28);
    SetSpriteAnimationIndex(s + 0x18fdc, *(int *)target_021a2b90->list == 0 ? 86 : 87);
    CB cb = target_02204fa0[433];
    cb.encodedThisAdjustment -= 112;
    ShowTransferRecordMessage(s, 0x70085, cb);
    SetControlVisibility(s + 0x1870c, 1);
    SetTransferWidgetAnimations(s, 12);
    SetControlVisibility(&((Widget *)(s + 0x27ec0))[3], 0);
    MoveTransferPromptCursor(s, &((Widget *)(s + 0x187e4))[*(int *)(p + 0x2c)], 3);
    s[0x25dd] = 0;
    SetSpriteAnimationIndex(s + 0x1914c, 93);
    *(int *)(s + 0x19178) = 0;
    SetTransferRecordActionButtons(s, 0);
  }
}
