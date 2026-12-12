/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordData ov005_021f5bb4_usa_GetTransferRecordData
#define GetTransferRecordByte target_021f5c58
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
extern "C" u8 GetTransferRecordByte(u8 *, int);

extern "C" u8 *GetTransferRecordData(u8 *s, int i) {
  u8 *p = target_021a2b90->list;
  if (GetTransferRecordByte(s, i) == 1)
    switch (*(int *)p) {
    case 0:
      return (u8 *)target_021a2b90 + 0x1e58 + i * 256;
    case 1:
      return (u8 *)target_021a2b90 + 0x8c80 + i * 256;
    case 2:
      return (u8 *)target_021a2b90 + 0xf8e8 +
             *(int *)(target_021a2b90->list + 0x30) * 0x30f0 + i * 256;
    }
  return 0;
}
