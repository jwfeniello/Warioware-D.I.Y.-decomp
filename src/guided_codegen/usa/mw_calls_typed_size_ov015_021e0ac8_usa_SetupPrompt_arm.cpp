/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WarnJobChangesLost ov015_021e0ac8_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern MemberCallbackRecord gJobEditorCallbacks[];
extern u8 gMessageBank[];
int GetMessageString(u8 *bank, int message);
void ActivateButtonAndPlaySound(JobEditor *, SceneSprite *button, int, int, int);
/* Opens the prompt window with `message` in the frame tilemap `frame`
 * (JOB_PROMPT_ARGS: the same layout for every prompt here). */
void SizePromptToText(JobEditor *, u8 *frame, int message, int, int, int, int, int);
/* Sets the prompt's callbacks: probably those of its first and second
 * buttons, then three more that are always gNoCallback here. */
void ShowPromptChoice2(JobEditor *, u8 *, MemberCallbackRecord first,
    MemberCallbackRecord second, MemberCallbackRecord, MemberCallbackRecord,
    MemberCallbackRecord);
}

/* JOB_CB_WARN_CHANGES_LOST, the second button of "Save?" on the way out:
 * asks "Your changes will not be saved. OK?"; yes leaves the screen
 * (JOB_CB_LEAVE), no asks "Exit job editing?" again
 * (JOB_CB_ASK_EXIT_AGAIN). */
extern "C" void WarnJobChangesLost(JobEditor *editor) {
  SizePromptToText(editor, editor->promptFrame,
                  GetMessageString(gMessageBank, JOB_MSG_CHANGES_LOST), JOB_PROMPT_ARGS);
  MemberCallbackRecord onYes, onNo;
  onNo = gJobEditorCallbacks[JOB_CB_ASK_EXIT_AGAIN];
  onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onYes = gJobEditorCallbacks[JOB_CB_LEAVE];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(editor, 0, onYes, onNo, gNoCallback, gNoCallback,
                  gNoCallback);
}
