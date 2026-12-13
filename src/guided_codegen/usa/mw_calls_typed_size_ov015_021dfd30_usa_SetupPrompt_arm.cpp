/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskExitJobEditing ov015_021dfd30_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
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

/* The exit button (JOB_BUTTON_EXIT): asks "Exit job editing?"; yes runs
 * ExitOrAskSaveJob (JOB_CB_EXIT_OR_ASK_SAVE). */
extern "C" void AskExitJobEditing(JobEditor *editor, SceneSprite *button) {
  ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
  SizePromptToText(editor, editor->promptFrame,
                  GetMessageString(gMessageBank, JOB_MSG_EXIT), JOB_PROMPT_ARGS);
  MemberCallbackRecord onYes;
  onYes = gJobEditorCallbacks[JOB_CB_EXIT_OR_ASK_SAVE];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(editor, 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
