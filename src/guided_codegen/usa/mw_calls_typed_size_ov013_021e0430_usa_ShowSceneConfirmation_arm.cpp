/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRecordSaveButton ov013_021e0430_usa_ShowSceneConfirmation
#define gNoCallback target_020bfc00
#define PauseRecordPlayback target_021e0828
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern MemberCallbackRecord gRecordHomeHandlers[];
void PauseRecordPlayback(RecordHome *, RecordHomeSprite *);
}

/* A sprite's virtual slot 4, given 0x8000 here (meaning unknown). */
struct RecordHomeSpriteCalls {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void setState(int);
};

/* The Save button: pauses the song if it plays (and on the title page
 * calls the play button's slot 4 with 0x8000), then asks "Save?"; yes
 * goes on to HOME_HANDLER_SAVE_CONFIRMED. */
extern "C" void OnRecordSaveButton(RecordHome *home, RecordHomeSprite *button) {
  ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  if (home->playing) {
    PauseRecordPlayback(home, &home->bars[HOME_BAR_PLAY]);
    if (home->page)
      ((RecordHomeSpriteCalls *)&home->bars[HOME_BAR_PLAY])->setState(0x8000);
  }
  int message = GetMessageString(gMessageBank, RECORD_HOME_MSG_SAVE);
  SizePromptToText((u8 *)home, home->windowFrame, message, HOME_PROMPT_FIRST_TILE, 1,
                   HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  MemberCallbackRecord onYes = gRecordHomeHandlers[HOME_HANDLER_SAVE_CONFIRMED];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)home, 0, onYes, gNoCallback, gNoCallback, gNoCallback,
                  gNoCallback);
}
