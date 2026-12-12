/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferSlotButton ov005_021eccdc_usa_SelectTransferSlotButton
#define gNoCallback target_020bfc00
#define ShowTransferMenuPrompt target_021fcb2c
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define UpdateTransferChoiceWidgets target_02201a5c
#define RefreshTransferPanelEntrySprites target_02201b00
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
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
extern int target_021a2b84, target_021a2bc8;
extern u8 *target_021a2b90;
void SetMessageArg(u8 *, int, u8 *), ExpandTextMarkers(u8 *, int),
    UpdateTransferChoiceWidgets(u8 *, u8 *, int, int),
    RefreshTransferPanelEntrySprites(u8 *, u8 *, MemberCallbackRecord);
}

extern "C" void SelectTransferSlotButton(u8 *s, u8 *button) {
  int slot = -1;
  for (int i = 0; i < 5; i++) {
    if (button == s + 0x9b44 + i * 0x170) {
      slot = i;
      break;
    }
  }
  if (slot < 0 || slot == target_021a2b84)
    return;
  int index = slot + target_021a2bc8 * 5;
  if (!(target_021a2b90 + index)[0x6cc]) {
    SetMessageArg(s + 0x28cc8, 0, target_021a2b90 + 0x2e4 + index * 19);
    ExpandTextMarkers(
        s + 0x28cc8,
        GetMessageString(gMessageBank,
                        (target_021a2b90 + index)[0x6fe] ? 0x70044 : 0x70042));
    ShowTransferMenuPrompt(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
    ConfigurePromptWindow_02038514(s, gNoCallback, gNoCallback);
  } else {
    if (target_021a2b84 >= 0)
      UpdateTransferChoiceWidgets(s, s + 0x9b44 + target_021a2b84 * 0x170, 0, 1);
    target_021a2b84 = slot;
    RefreshTransferPanelEntrySprites(s, button, gNoCallback);
  }
}
