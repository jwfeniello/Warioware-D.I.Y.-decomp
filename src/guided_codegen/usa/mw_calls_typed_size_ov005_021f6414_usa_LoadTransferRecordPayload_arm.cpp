/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferRecordPayload ov005_021f6414_usa_LoadTransferRecordPayload
#define GetTransferBuffer_02202904 target_02202904
#define StartTransferPayloadLoadAlt target_02203508
#define StartTransferPayloadLoad target_022034c8
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowTransferRecordMessage target_021f5544
#define SetControlVisibility target_0200ea20
#define SetTransferWidgetAnimations target_022025a8
#define MoveTransferPromptCursor target_022026f8
#define SetTransferRecordActionButtons target_021f5a68
#define GetTransferRecordSlotAtOffset target_021f5b68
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
extern "C" {
int GetTransferRecordSlotAtOffset(u8 *, int);
void *GetTransferBuffer_02202904(u8 *, int, int *);
void StartTransferPayloadLoadAlt(u8 *, void *, int, int),
    StartTransferPayloadLoad(u8 *, void *, int, int);
extern CB target_02205fa0[];
}

extern "C" void LoadTransferRecordPayload(u8 *s) {
  int size = 0;
  void *data = GetTransferBuffer_02202904(s, 0, &size);
  int expected = 0, offset = 0;
  switch (*(int *)target_021a2b90->list) {
  case 2:
    expected = 65536;
    break;
  case 0:
    expected = 65536;
    break;
  case 1:
    expected = 0x111f4;
    offset = 0x11f4;
    break;
  }
  if (expected == *(int *)((u8 *)target_021a2b90 + 0x1e54))
    StartTransferPayloadLoadAlt(s, data, size, offset);
  else
    StartTransferPayloadLoad(s, data, size, offset);
  *(CB *)(s + 0x2588) = target_02205fa0[0];
}
