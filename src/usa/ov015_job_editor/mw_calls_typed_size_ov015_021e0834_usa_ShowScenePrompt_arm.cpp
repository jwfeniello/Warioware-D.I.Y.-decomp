/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitOrAskSaveJob ov015_021e0834_usa_ShowScenePrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
#define gWorkCreation target_021b5d24
#define AreGamesEqual target_020308d8
#define LeaveJobEditor target_021e0a70
/* NAMES END */
#include "generated/member_callback.h"
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern MemberCallbackRecord gJobEditorCallbacks[];
extern u8 gMessageBank[];
int GetMessageString(u8 *bank, int message);
void SizePromptToText(JobEditor *, u8 *frame, int message, int, int, int, int, int);
void ShowPromptChoice2(JobEditor *, u8 *, MemberCallbackRecord first,
    MemberCallbackRecord second, MemberCallbackRecord, MemberCallbackRecord,
    MemberCallbackRecord);
/* gSaveManager.workBuffers[1]: the game being worked on. */
extern u8 gWorkCreation[];
/* The word at gSaveManager + 0x23000 (SaveManager.savedCopy in
 * wwdiy/save.h) holds a pointer to a game here; ov012 compares the edited
 * game with it the same way, so it is probably the game as last saved. */
extern u8 target_021c5d24[];
int AreGamesEqual(u8 *, u8 *);
void LeaveJobEditor(JobEditor *);
}

/* JOB_CB_EXIT_OR_ASK_SAVE, the yes of "Exit job editing?": leaves the
 * screen when the job has no unsaved changes, otherwise asks "Save?"; yes
 * saves and leaves (JOB_CB_SAVE_AND_LEAVE), no warns that the changes are
 * lost (JOB_CB_WARN_CHANGES_LOST). */
extern "C" void ExitOrAskSaveJob(JobEditor *editor) {
  int saved =
      AreGamesEqual(gWorkCreation, (u8 *)(*(int *)(target_021c5d24)));
  if (saved != 0) {
    LeaveJobEditor(editor);
  } else {
    int message = GetMessageString(gMessageBank, JOB_MSG_SAVE);
    SizePromptToText(editor, editor->promptFrame, message, JOB_PROMPT_ARGS);
    MemberCallbackRecord onYes, onNo;
    onNo = gJobEditorCallbacks[JOB_CB_WARN_CHANGES_LOST];
    onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    onYes = gJobEditorCallbacks[JOB_CB_SAVE_AND_LEAVE];
    onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(editor, 0, onYes, onNo, gNoCallback,
                    gNoCallback, gNoCallback);
  }
}
