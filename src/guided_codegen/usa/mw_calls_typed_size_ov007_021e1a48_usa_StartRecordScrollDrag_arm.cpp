/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordScrollDrag ov007_021e1a48_usa_StartRecordScrollDrag
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSlotEnabled target_0220185c
#define SetTransferWidgetAnimations target_022025a8
#define ReleaseTransferChannelItem target_021e6cbc
#define ShowTransferModePanelLayout target_021fa784
#define SetControlVisibility target_0200ea20
#define ConfigureTransferPrompt target_021fff34
#define ShowTransferChoiceMessage target_021e8788
#define RefreshTransferRecordList target_021f43c0
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_021e5260[];
void DrawTransferModeTilemap(u8 *), SetTransferPromptEnabled(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferWidgetAnimations(u8 *, int),
    ReleaseTransferChannelItem(u8 *), ShowTransferModePanelLayout(u8 *, int),
    SetControlVisibility(void *, int), ConfigureTransferPrompt(u8 *, int, int, CB),
    target_021e8744(u8 *), ShowTransferChoiceMessage(u8 *, void *);
}
struct Drag {
  u8 pad[0xd0];
  int x, y, origin;
  u8 moved;
};
struct Store {
  u8 pad[0xf64];
  Drag scroll;
};
extern "C" {
extern Store *target_021a2b90;
extern u8 gTouchInput[];
void PlaySoundEffect(void *, int), SetEntryAnimation(void *, int, int),
    RefreshTransferRecordList(u8 *, int);
unsigned short *GetTouchPosition(void *);
}

extern "C" void StartRecordScrollDrag(u8 *s, u8 *w) {
  PlaySoundEffect(s + 0xf350, 5);
  {
    CB cb = target_021e5260[37];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x74) = cb;
  }
  {
    CB cb = target_021e5260[39];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x5c) = cb;
  }
  *(int *)(s + 0x11964) = 1;
  *(int *)(s + 0x11f54) = GetTouchPosition(gTouchInput)[0];
  *(int *)(s + 0x11f58) = GetTouchPosition(gTouchInput)[1];
  for (int i = 0; i < 9; i++)
    SetEntryAnimation(&((Widget *)(s + 0x51fc))[i + 50], 0, 1);
  SetEntryAnimation(s + 0xa6cc, 0, 1);
  SetEntryAnimation(s + 0xa83c, 0, 1);
  *(int *)(s + 0x11f68) = *(short *)(s + 0x99f2);
  PlaySoundEffect(s + 0xf350, 44);
  PlaySoundEffect(s + 0xf350, 46);
  s[0x19038] = 0;
}
