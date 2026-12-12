/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferWidgetPriorities ov005_021f3acc_usa_SetTransferWidgetPriorities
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
struct W {
  u8 pad[0x164];
  unsigned short lower : 10, priority : 2, upper : 4;
  u8 end[10];
};
struct Screen {
  u8 pad0[0x11bcc];
  W rows[24];
  u8 pad1[0x13f24 - 0x11bcc - 24 * 0x170];
  W grid[2][2];
  u8 pad2[0x27ec0 - 0x13f24 - 4 * 0x170];
  W extra[3];
};

static inline void setWidgetPriority(W *w, unsigned short value) {
  w->priority = value;
}

extern "C" void SetTransferWidgetPriorities(Screen *s,
                                                               unsigned short level) {
  for (int i = 0; i < 2; ++i)
    setWidgetPriority(&s->rows[i + 2], level);
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      setWidgetPriority(&s->grid[i][j], level);
  setWidgetPriority(&s->rows[5], level);
  setWidgetPriority(&s->extra[2], level);
  for (int i = 10; i <= 23; ++i)
    setWidgetPriority(&s->rows[i], level);
}
