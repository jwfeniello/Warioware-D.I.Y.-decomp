/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_021e7728 ov005_021e7728_usa_UpdateControlCallbacks
#define gNoCallback target_020bfc00
#define SetTransferSlotEnabled target_0220185c
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define StartTransferPromptIfEnabled target_021e6ce8
#define StartTransferPromptAction target_021fc26c
#define SetTransferDialogText target_021fc71c
#define ShowTransferMenuPrompt target_021fcb2c
#define ResetControlCallbackState target_021fce5c
#define SetTransferSelectionAnimation target_021fce78
#define GetTransferMessageBuffer target_02202524
#define StartTransferPromptAnimation target_02202800
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_02205ed0;
extern MemberCallbackRecord target_02204fa0[];
void ExpandTextMarkers(u8 *, int);
void SetMessageArg(u8 *, int, int);
void StartTransferPromptIfEnabled(u8 *);
void StartTransferPromptAction(u8 *, Callback);
void SetTransferDialogText(u8 *, u8 *, int);
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
void target_021fcbf4(u8 *, int, int, int, int);
void ResetControlCallbackState(u8 *);
void SetTransferSelectionAnimation(u8 *, int, int, int);
void SetTransferSlotEnabled(u8 *, int, int, int);
u8 *GetTransferMessageBuffer(u8 *, int);
void StartTransferPromptAnimation(u8 *, int, int);
}
extern "C" void UpdateControlCallbacks_021e7728(u8 *editor) {
  StartTransferPromptIfEnabled(editor);
  *(MemberCallbackRecord *)(editor + 0x2588) = gNoCallback;
  StartTransferPromptAnimation(editor, gNoCallback.functionAddress,
                  gNoCallback.encodedThisAdjustment);
  u8 *selectedResource = GetTransferMessageBuffer(editor, *(int *)(editor + 0x25b8));
  SetMessageArg(editor + 0x28cc8, 11, (int)selectedResource);
  int result96 = GetMessageString(gMessageBank, 458895);
  ExpandTextMarkers(editor + 0x28cc8, result96);
  ShowTransferMenuPrompt(editor, *(int *)(editor + 0x28ccc), editor + 0x28610,
                  editor + 0x28b4c);
  MemberCallbackRecord callback0, callback1;
  callback1 = target_02204fa0[487];
  callback1.encodedThisAdjustment -= 112;
  callback0 = target_02204fa0[412];
  callback0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, callback0, callback1, gNoCallback,
                  gNoCallback, gNoCallback);
  ResetControlCallbackState(editor);
  target_021fcbf4(editor, 0, 1, *(int *)(editor + 0x25b8),
                  *(int *)(editor + 0x25c0));
  SetTransferSelectionAnimation(editor, *(int *)(editor + 0x25b8), 0, 1);
  SetTransferSlotEnabled(editor, 1, 0, 1);
  SetTransferSlotEnabled(editor, 3, 0, 1);
  SetTransferSlotEnabled(editor, 4, 0, 1);
  *(u8 *)(editor + 0x25de) = 0;
  SetMessageArg(editor + 0x28cc8, 0, *(int *)(editor + 0x39fb0));
  int result424 = GetMessageString(gMessageBank, 458752);
  ExpandTextMarkers(editor + 0x28cc8, result424);
  SetTransferDialogText(editor, (u8 *)(*(int *)(editor + 0x28ccc)), 1);
  StartTransferPromptAction(editor, target_02205ed0);
}
