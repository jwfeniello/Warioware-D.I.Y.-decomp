#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[];
extern SceneCallback gRecordHomeHandlers[];
int PickSavingMessage(RecordHome *);
void ShowPromptPlain(u8 *, MenuPromptSprite *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), StartSaveJob(MenuPromptSprite *, int),
    PlaySoundEffect(MusicSound *, int);
}

/* The saving window's style, passed to StartSaveJob (meaning not
 * known). */
#define SAVING_WINDOW_STYLE 9

/* "Save?" of the Save button, yes (HOME_HANDLER_SAVE_CONFIRMED): opens the
 * saving window without buttons, showing "Saving record!" or a break
 * reminder, plays the saving sound and sets the busy flag; when the window
 * is done the screen stays (HOME_HANDLER_SAVED). */
extern "C" void OpenSavingWindow(RecordHome *home) {
  int message = GetMessageString(gMessageBank, PickSavingMessage(home));
  SizePromptToText((u8 *)home, home->windowFrame, message, HOME_PROMPT_FIRST_TILE, 1,
                   HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  ShowPromptPlain((u8 *)home, &home->savingWindow, gNoCallback);
  SetSpriteAnimationIndex(home->savingWindow.sprite.image, HOME_SAVING_ANIMATION);
  StartSaveJob(&home->savingWindow, SAVING_WINDOW_STYLE);
  SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_SAVED];
  onDone.adjust -= SCENE_CALLBACK_ADJUST;
  home->savingWindow.sprite.done = onDone;
  PlaySoundEffect(&home->effectSound, HOME_SOUND_SAVING);
  target_0219f010[HOME_SYSTEM_BUSY] = 1;
}
