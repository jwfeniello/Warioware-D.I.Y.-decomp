/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskSaveRecordBeforeQuit ov013_021e116c_usa_ShowSceneStatePrompt
#define FadeOutRecordHome target_021e13d8
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define ResetPreviewPlayback target_021e06a0
#define AreRecordsEqual target_02032054
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern int gEditLock;
void ResetPreviewPlayback(RecordHome *, int);
/* A pointer to another copy of the record, probably as it was when the
 * screen opened (docs/microgame_editor.md says the same of the game). */
extern u8 *target_021c5d24;
extern MemberCallbackRecord gRecordHomeHandlers[];
int AreRecordsEqual(void *, u8 *);
void FadeOutRecordHome(RecordHome *);
}

/* After "Quit ...?" (HOME_HANDLER_ASK_SAVE): stops the song; a read-only
 * or unchanged record leaves at once (FadeOutRecordHome), otherwise
 * it asks "Save?": yes saves and leaves (HOME_HANDLER_SAVE_AND_LEAVE), no
 * asks whether to discard the changes (HOME_HANDLER_ASK_DISCARD). */
extern "C" void AskSaveRecordBeforeQuit(RecordHome *home) {
  ResetPreviewPlayback(home, 0);
  if (gEditLock == RECORD_HOME_EDIT_READ_ONLY || AreRecordsEqual(gSaveManagerHigh.writeRecord,
                                              target_021c5d24)) {
    FadeOutRecordHome(home);
  } else {
    int message = GetMessageString(gMessageBank, RECORD_HOME_MSG_SAVE);
    SizePromptToText((u8 *)home, home->windowFrame, message, HOME_PROMPT_FIRST_TILE, 1,
                     HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
    MemberCallbackRecord onYes, onNo;
    onNo = gRecordHomeHandlers[HOME_HANDLER_ASK_DISCARD];
    onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    onYes = gRecordHomeHandlers[HOME_HANDLER_SAVE_AND_LEAVE];
    onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2((u8 *)home, 0, onYes, onNo, gNoCallback,
                    gNoCallback, gNoCallback);
  }
}
