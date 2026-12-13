/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSavingWindowThenLeave ov013_021e128c_usa_OpenSceneActionPrompt
#define GetScenePromptConfig target_0203a2dc
#define PickSavingMessage target_021e20ac
#define ShowPromptPlain target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define gEditLock target_021a2c24
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[];
extern SceneCallback gRecordHomeHandlers[];
int PickSavingMessage(RecordHome *);
void ShowPromptPlain(u8 *, MenuPromptSprite *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), GetScenePromptConfig(MenuPromptSprite *, int),
    PlaySoundEffect(MusicSound *, int);
}

extern "C" int gEditLock;

/* The saving window's style, passed to GetScenePromptConfig (meaning not
 * known; RECORD_HOME_EDIT_2 uses the second). */
#define SAVING_WINDOW_STYLE 9
#define SAVING_WINDOW_STYLE_2 11

/* "Save?" when quitting, yes (HOME_HANDLER_SAVE_AND_LEAVE): opens the
 * saving window without buttons, showing "Saving record!" or a break
 * reminder, plays the saving sound and sets the busy flag; when the window
 * is done the screen leaves (HOME_HANDLER_SAVED_LEAVE). */
extern "C" void OpenSavingWindowThenLeave(RecordHome *home) {
  int message = GetMessageString(gMessageBank, PickSavingMessage(home));
  SizePromptToText((u8 *)home, home->windowFrame, message, HOME_PROMPT_FIRST_TILE, 1,
                   HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  ShowPromptPlain((u8 *)home, &home->savingWindow, gNoCallback);
  SetSpriteAnimationIndex(home->savingWindow.sprite.image, HOME_SAVING_ANIMATION);
  SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_SAVED_LEAVE];
  onDone.adjust -= SCENE_CALLBACK_ADJUST;
  home->savingWindow.sprite.done = onDone;
  switch (gEditLock) {
  case RECORD_HOME_EDIT_FREE:
  case RECORD_HOME_EDIT_LESSON:
    GetScenePromptConfig(&home->savingWindow, SAVING_WINDOW_STYLE);
    break;
  case RECORD_HOME_EDIT_2:
    GetScenePromptConfig(&home->savingWindow, SAVING_WINDOW_STYLE_2);
    break;
  }
  PlaySoundEffect(&home->effectSound, HOME_SOUND_SAVING);
  target_0219f010[HOME_SYSTEM_BUSY] = 1;
}
