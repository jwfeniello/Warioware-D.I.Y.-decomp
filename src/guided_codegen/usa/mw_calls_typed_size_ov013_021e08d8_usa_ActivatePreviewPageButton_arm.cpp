/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRecordMakeButton ov013_021e08d8_usa_ActivatePreviewPageButton
#define ActivateButtonAndPlaySound target_02037bd4
#define gEditLock target_021a2c24
#define HideBgLayers_021e1984 target_021e1984
#define RestartControlAnimation target_0200f274
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[], target_020ca010[];
extern int gEditLock;
extern SceneCallback gRecordHomeHandlers[];
void HideBgLayers_021e1984(RecordHome *),
    RestartControlAnimation(SceneList *, int), ResetMenuSoundState(u8 *, int),
    ShowControlWithParams(void *, int, int, int, int);
}

/* The page button of both pages. On the title page it locks the scene's
 * control and restarts its animation, which opens the keyboard when done
 * (HOME_HANDLER_OPEN_KEYBOARD). On the song page (Make) it fades the music
 * out, stops the song, and fades the screen out into the music editor
 * (HOME_HANDLER_OPEN_EDITOR); a read-only record plays sound variant 3. */
extern "C" void OnRecordMakeButton(RecordHome *home, RecordHomeSprite *button) {
  if (home->pageTabGroup.selected == RECORD_HOME_PAGE_TITLE) {
    ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
    RestartControlAnimation(&home->base.control, 8);
    SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_OPEN_KEYBOARD];
    onDone.adjust -= SCENE_CALLBACK_ADJUST;
    home->base.control.done = onDone;
    home->base.control.flags |= SCENE_CONTROL_LOCKED;
    return;
  }
  ResetMenuSoundState(target_020ca010, HOME_MUSIC_FADE_FRAMES);
  if (home->playing) {
    home->playing = 0;
    target_0219f010[HOME_SYSTEM_BUSY] = 0;
    HideBgLayers_021e1984(home);
  }
  if (gEditLock == RECORD_HOME_EDIT_READ_ONLY)
    ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 3, 0);
  else
    ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  ShowControlWithParams(&home->fade, RECORD_HOME_FADE_OUT, RECORD_HOME_FADE_FRAMES, 8, 1);
  SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_OPEN_EDITOR];
  onDone.adjust -= SCENE_CALLBACK_ADJUST;
  home->fade.done = onDone;
}
