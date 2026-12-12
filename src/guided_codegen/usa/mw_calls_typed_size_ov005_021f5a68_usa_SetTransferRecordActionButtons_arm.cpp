/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferRecordActionButtons ov005_021f5a68_usa_SetTransferRecordActionButtons
#define SetTransferSlotEnabled target_0220185c
#define GetTransferRecordSlotAtOffset target_021f5b68
#define GetTransferRecordActionValue target_021f5cd0
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowTransferRecordMessage target_021f5544
#define SetControlVisibility target_0200ea20
#define SetTransferWidgetAnimations target_022025a8
#define MoveTransferPromptCursor target_022026f8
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
    target_021f5a68(u8 *, int);
}
extern "C" {
int GetTransferRecordSlotAtOffset(u8 *, int), GetTransferRecordActionValue(u8 *, int);
void SetTransferSlotEnabled(u8 *, int, int, int);
}

extern "C" void SetTransferRecordActionButtons(u8 *s,
                                                                  int enabled) {
  int index = *(int *)(target_021a2b90->list + 0x20);
  int exists = index >= 0;
  int locked = 0;
  if (exists)
    locked = GetTransferRecordActionValue(s, GetTransferRecordSlotAtOffset(s, index));
  SetTransferSlotEnabled(s, 15, enabled, 0);
  SetTransferSlotEnabled(s, 16, enabled && exists && !locked, 0);
  if (*(int *)target_021a2b90->list == 1)
    SetTransferSlotEnabled(s, 17, enabled && exists, 0);
}
