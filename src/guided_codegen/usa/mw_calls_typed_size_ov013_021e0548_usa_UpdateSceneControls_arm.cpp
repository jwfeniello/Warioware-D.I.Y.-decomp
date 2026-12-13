/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRecordScene25Button ov013_021e0548_usa_UpdateSceneControls
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_020ca010[];   /* probably the menu music player */
extern u8 target_0219f010[];
extern SceneCallback gRecordHomeHandlers[];
void ResetMenuSoundState(u8 *, int);
void ShowControlWithParams(void *, int, int, int, int);
}

/* The third menu button: fades the music and the screen out, then calls
 * scene mode 25 (HOME_HANDLER_OPEN_SCENE_25), and clears the busy flag. */
extern "C" void OnRecordScene25Button(RecordHome *home,
                                                       RecordHomeSprite *button) {
  ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  ResetMenuSoundState(target_020ca010, HOME_MUSIC_FADE_FRAMES);
  ShowControlWithParams(&home->fade, RECORD_HOME_FADE_OUT, RECORD_HOME_FADE_FRAMES, 1, 1);
  {
    SceneCallback callback = gRecordHomeHandlers[HOME_HANDLER_OPEN_SCENE_25];
    callback.adjust -= SCENE_CALLBACK_ADJUST;
    home->fade.done = callback;
  }
  target_0219f010[HOME_SYSTEM_BUSY] = 0;
}
