/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSlotActions ov005_021ed7dc_usa_UpdateTransferSlotActions
#define SetTransferSlotEnabled target_0220185c
#define GetTransferRecordInPair target_021ed528
#define SetTransferDialogText target_021fc71c
#define FindTransferRecordSlot target_02202ae0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define SetTransferPromptEnabled target_02201bec
#define SetTransferWidgetAnimations target_022025a8
#define ShowTransferModePanelLayout target_021fa784
#define HideTransferPanel target_02202e40
#define SetTransferSelectionPreview target_02201e48
#define MemCopyAsm target_020956d8
#define SetControlVisibility target_0200ea20
#define FocusTransferRecordEntry target_021ede64
#define SeekControlAnimationToEnd target_0200e360
#define SetSpriteAnimationIndex target_0200aa2c
#define HideTransferPanelControls4 target_02202574
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern int target_021a2b80, target_021a2bd0, target_021a2bd8;
extern u8 *target_021a2b90, *target_021a2bb8;
void SetTransferPromptEnabled(u8 *, int, int), SetTransferSlotEnabled(u8 *, int, int, int),
    SetTransferWidgetAnimations(u8 *, int), ShowTransferModePanelLayout(u8 *, int),
    HideTransferPanel(u8 *), SetTransferSelectionPreview(u8 *, int, int, int),
    MemCopyAsm(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    FocusTransferRecordEntry(u8 *, u8 *), SeekControlAnimationToEnd(u8 *),
    target_021eda80(u8 *, int, int), SetSpriteAnimationIndex(u8 *, short),
    HideTransferPanelControls4(u8 *);
}
struct Button {
  u8 data[0x170];
};
extern "C" {
extern int target_021a2b84, target_021a2bc8;
u8 *GetTransferRecordInPair(u8 *, int, int);
int FindTransferRecordSlot(u8 *, int, u8 *, int);
void SetMessageArg(u8 *, int, u8 *), ExpandTextMarkers(u8 *, int),
    SetTransferDialogText(u8 *, int, int);
}

extern "C" void UpdateTransferSlotActions(u8 *s) {
  int occupied =
      *(int *)(GetTransferRecordInPair(s, target_021a2b80, target_021a2bd0) + 8) != 0;
  if (occupied) {
    SetTransferSlotEnabled(s, 5, 0, 0);
    if (!target_021a2bd8) {
      *(MemberCallbackRecord *)(s + 167308) = target_02204fa0[314];
      SetTransferSlotEnabled(s, 7, 1, 0);
    }
    if (FindTransferRecordSlot(s, target_021a2b80,
                        target_021a2bb8 + target_021a2b80 * 512 +
                            target_021a2bd0 * 256,
                        0)) {
      SetTransferSlotEnabled(s, 6, 0, 0);
    } else {
      *(MemberCallbackRecord *)(s + 167300) = target_02205fa0[89];
      SetTransferSlotEnabled(s, 6, 1, 0);
    }
  } else {
    if (!target_021a2bd8) {
      *(MemberCallbackRecord *)(s + 167292) = target_02204fa0[312];
      SetTransferSlotEnabled(s, 5, 1, 0);
    }
    SetTransferSlotEnabled(s, 6, 0, 0);
    SetTransferSlotEnabled(s, 7, 0, 0);
  }
  int msg;
  if (!target_021a2bd8)
    msg = occupied ? 0x70005 : 0x70004;
  else {
    msg = 0x70008;
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 2; j++) {
        if (*(int *)(GetTransferRecordInPair(s, i, j) + 8)) {
          msg = 0x70006;
          break;
        }
      }
    }
    if (msg == 0x70008) {
      int slot = target_021a2b84 + 5 * target_021a2bc8;
      SetMessageArg(s + 0x28cc8, 0, target_021a2b90 + 0x2e4 + slot * 19);
      ExpandTextMarkers(s + 0x28cc8, GetMessageString(target_021a2760, msg));
      SetTransferDialogText(s, *(int *)(s + 0x28ccc), 0);
      return;
    }
  }
  SetTransferDialogText(s, GetMessageString(target_021a2760, msg), 0);
}
