/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayTransferIdentifiers ov005_021ed358_usa_DisplayTransferIdentifiers
#define gKeyInput target_020c975c
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferWidgetInactive target_02202b90
#define TryOpenTransferPrompt target_022005a0
#define GetTransferRecordInPair target_021ed528
#define MemClear target_020b68d0
#define snprintf target_020ab05c
#define DrawSceneText_02201974 target_02201974
#define QueueCanvasToVram target_01ff87cc
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define gNoCallback target_020bfc00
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
typedef void (*Draw)(u8 *, int, int, int, int, int);
extern "C" {
extern int target_021a2b80, target_021a2bd0, target_021a2bd8;
extern u8 gKeyInput[], target_02208460[];
extern MemberCallbackRecord target_02205990;
int MarkTransferPromptRequestAndCheckIdle(u8 *), IsTransferWidgetInactive(u8 *),
    TryOpenTransferPrompt(u8 *, MemberCallbackRecord, MemberCallbackRecord);
u8 *GetTransferRecordInPair(u8 *, int, int);
void MemClear(u8 *, int), snprintf(u8 *, int, u8 *, ...),
    DrawSceneText_02201974(u8 *, u8 *, int, int, int, int),
    QueueCanvasToVram(u8 *, int, int);
}

extern "C" void DisplayTransferIdentifiers(u8 *s) {
  int b;
  if (!MarkTransferPromptRequestAndCheckIdle(s))
    return;
  if (IsTransferWidgetInactive(s)) {
    u8 *entry = GetTransferRecordInPair(s, target_021a2b80, target_021a2bd0);
    if (target_021a2bd8 && *(int *)(entry + 8) &&
        ((gKeyInput[0x78] ? *(int *)(gKeyInput + 4) : 0) & 0x784) &&
        (gKeyInput[0x78] ? *(int *)gKeyInput : 0) == 0x784) {
      u8 text[24];
      MemClear(text, 24);
      int a, ah, al, bh, bl;
      a = *(int *)(entry + 4);
      b = *(int *)(entry + 16);
      ah = a / 100000;
      al = a % 100000;
      bh = b / 100000;
      bl = b % 100000;
      snprintf(text, 24, target_02208460, ah, al, bh, bl);
      text[23] = 0;
      (*(Draw **)(s + 0x28c14))[2](s + 0x28c00, 0, 96, 0, 160, 16);
      DrawSceneText_02201974(s, text, 252, 4, 32, 1);
      QueueCanvasToVram(s + 0x28bd8, 22, 32);
    }
  }
  if (TryOpenTransferPrompt(s, target_02205990, gNoCallback))
    return;
}
