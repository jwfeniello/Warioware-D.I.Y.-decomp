/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferScrollDrag ov005_021f72b0_usa_StartTransferScrollDrag
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define RefreshTransferRecordList target_021f43c0
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSlotEnabled target_0220185c
#define SetTransferWidgetAnimations target_022025a8
#define ReleaseTransferChannelItem target_021e6cbc
#define ShowTransferModePanelLayout target_021fa784
#define SetControlVisibility target_0200ea20
#define ConfigureTransferPrompt target_021fff34
#define ResetTransferChoiceWidgets5To6 target_021e8744
#define ShowTransferChoiceMessage target_021e8788
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_02204fa0[];
void DrawTransferModeTilemap(u8 *), SetTransferPromptEnabled(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferWidgetAnimations(u8 *, int),
    ReleaseTransferChannelItem(u8 *), ShowTransferModePanelLayout(u8 *, int),
    SetControlVisibility(void *, int), ConfigureTransferPrompt(u8 *, int, int, CB),
    ResetTransferChoiceWidgets5To6(u8 *), ShowTransferChoiceMessage(u8 *, void *);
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

extern "C" void StartTransferScrollDrag(u8 *s, u8 *w) {
  Drag *p = &target_021a2b90->scroll;
  PlaySoundEffect(s + 0x4bb88, 5);
  {
    CB cb = target_02204fa0[161];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x74) = cb;
  }
  {
    CB cb = target_02204fa0[160];
    cb.encodedThisAdjustment -= 112;
    *(CB *)(w + 0x5c) = cb;
  }
  p->x = GetTouchPosition(gTouchInput)[0];
  p->y = GetTouchPosition(gTouchInput)[1];
  for (int i = 0; i < 9; i++)
    SetEntryAnimation(&((Widget *)(s + 0x11bcc))[i + 13], 0, 1);
  SetEntryAnimation(s + 0x13b6c, 0, 1);
  SetEntryAnimation(s + 0x13cdc, 0, 1);
  p->origin = *(short *)(s + 0x12e92);
  RefreshTransferRecordList(s, -1);
  PlaySoundEffect(s + 0x4bb88, 44);
  PlaySoundEffect(s + 0x4bb88, 46);
  p->moved = 0;
}
