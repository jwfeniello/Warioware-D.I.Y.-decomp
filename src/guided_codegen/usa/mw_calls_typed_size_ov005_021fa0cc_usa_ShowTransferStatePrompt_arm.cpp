/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferStatePrompt ov005_021fa0cc_usa_ShowTransferStatePrompt
#define gNoCallback target_020bfc00
#define ShowTransferMenuPrompt target_021fcb2c
#define IsSaveRecordMatchDefault target_02040060
#define CheckShopRecordAvailable target_02040038
#define IsTransferSendModeActive target_021fa288
#define SetTransferPromptCallbackSetFlag target_021fa2b8
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define SetTransferDialogText target_021fc71c
#define IncrementTransferCountAndShowPrompt target_021e8054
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
int IsSaveRecordMatchDefault(u8 *), CheckShopRecordAvailable(u8 *);
void SetTransferDialogText(u8 *, int, int), IncrementTransferCountAndShowPrompt(u8 *);
}
extern "C" {
int IsTransferSendModeActive(u8 *);
void SetTransferPromptCallbackSetFlag(u8 *);
}

extern "C" void ShowTransferStatePrompt(u8 *s) {
  *(int *)(s + 0x25c4) = 1;
  if (!IsSaveRecordMatchDefault(s + 0x191f4) && IsTransferSendModeActive(s)) {
    u8 *save = *(u8 **)(s + 0x22bd4);
    if (!save[0x2c9a])
      save[0x2c9a] = 1;
  }
  if (IsSaveRecordMatchDefault(s + 0x191f4)) {
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7004c), s + 0x28610,
                    s + 0x28b60);
    MemberCallbackRecord next = target_02204fa0[291];
    next.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(s, 0, next, gNoCallback, gNoCallback,
                    gNoCallback, gNoCallback);
    *(int *)(s + 0x25c4) = 0;
  } else if (CheckShopRecordAvailable(s + 0x191f4)) {
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7004c), s + 0x28610,
                    s + 0x28b60);
    MemberCallbackRecord next = target_02204fa0[290];
    next.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(s, 0, next, gNoCallback, gNoCallback,
                    gNoCallback, gNoCallback);
  } else
    SetTransferPromptCallbackSetFlag(s);
}
