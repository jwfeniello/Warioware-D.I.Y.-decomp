#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[];
extern SaveManagerHigh gSaveManagerHigh;
extern SceneCallback gRecordHomeHandlers[];
void SetSpriteAnimationIndex(u8 *, int);
void ClearMotion(u8 *);
}
extern "C" void StopRecordPreviewVoices(RecordHome *);

/* The play button while the song plays (pause): its next press plays
 * again (HOME_HANDLER_PLAY_35); clears the busy flag, stops the song where
 * it is and shows the stopped playhead. */
extern "C" void PauseRecordPlayback(RecordHome *home, RecordHomeSprite *button) {
  ShowButtonStateAndPlaySound((u8 *)home, (u8 *)button, 1, 1, 0);
  {
    SceneCallback onPress = gRecordHomeHandlers[HOME_HANDLER_PLAY_35];
    onPress.adjust -= SCENE_CALLBACK_ADJUST;
    button->press = onPress;
  }
  target_0219f010[HOME_SYSTEM_BUSY] = 0;
  home->playing = 0;
  ClearMotion(home->topSprites[HOME_TOP_PLAYHEAD].motion);
  if (HOME_UBYTE(((RecordFile *)gSaveManagerHigh.writeRecord)->song.option) != 0) {
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_OPTION_STOPPED);
  } else {
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_STOPPED);
  }
  StopRecordPreviewVoices(home);
}
