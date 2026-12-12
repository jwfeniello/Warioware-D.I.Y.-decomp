/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScenePrompt ov005_021fc3b8_usa_UpdateScenePrompt
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define CheckScenePromptState target_02203548
#define Transfer_GetByte31A8 target_0202644c
#define IsScenePromptReady target_02201358
#define IsTransferWidgetActive target_02202b54
#define GetTransferContext_020263b8 target_020263b8
#define InvokeTransferStateCallback target_021fc198
#define HideTransferPromptControls target_020387d4
#define SetTransferPromptCallback target_021fc004
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
int MarkTransferPromptRequestAndCheckIdle(u8 *), CheckScenePromptState(u8 *), Transfer_GetByte31A8(u8 *),
    IsScenePromptReady(u8 *), IsTransferWidgetActive(u8 *);
u8 *GetTransferContext_020263b8();
void InvokeTransferStateCallback(u8 *), HideTransferPromptControls(u8 *),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord),
    PlaySoundEffectAlt(u8 *, int);
}
extern "C" void UpdateScenePrompt(u8 *scene) {
  if (!MarkTransferPromptRequestAndCheckIdle(scene))
    return;
  if (*(int *)(scene + 0x2588)) {
    if (!scene[0x2551])
      return;
    if (CheckScenePromptState(scene))
      return;
    if (Transfer_GetByte31A8(GetTransferContext_020263b8()))
      return;
    if (IsScenePromptReady(scene))
      return;
    InvokeTransferStateCallback(scene);
  }
  if (*(int *)(scene + 0x2588))
    return;
  if (*(int *)(scene + 0x2534) < 60)
    return;
  if (!IsTransferWidgetActive(scene))
    return;
  HideTransferPromptControls(scene);
  SetTransferPromptCallback(scene, 0, gNoCallback);
  PlaySoundEffectAlt(scene + 0x4bb80, 15);
}
