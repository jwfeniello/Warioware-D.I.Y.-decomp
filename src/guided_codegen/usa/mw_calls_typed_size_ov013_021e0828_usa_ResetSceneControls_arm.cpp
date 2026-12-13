/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PauseRecordPlayback ov013_021e0828_usa_ResetSceneControls
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define UpdateAnimationTimer target_0200d814
#define HideBgLayers_021e1984 target_021e1984
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern u8 target_0219f010[];
extern SaveManagerHigh gSaveManagerHigh;
extern SceneCallback gRecordHomeHandlers[];
void SetSpriteAnimationIndex(u8 *, int);
void UpdateAnimationTimer(u8 *);
}
extern "C" void HideBgLayers_021e1984(RecordHome *);

/* The play button while the song plays (pause): its next press plays
 * again (HOME_HANDLER_PLAY_35); clears the busy flag, stops the song where
 * it is and shows the stopped playhead. */
extern "C" void PauseRecordPlayback(RecordHome *home, RecordHomeSprite *button) {
  ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 1, 1, 0);
  {
    SceneCallback onPress = gRecordHomeHandlers[HOME_HANDLER_PLAY_35];
    onPress.adjust -= SCENE_CALLBACK_ADJUST;
    button->press = onPress;
  }
  target_0219f010[HOME_SYSTEM_BUSY] = 0;
  home->playing = 0;
  UpdateAnimationTimer(home->topSprites[HOME_TOP_PLAYHEAD].motion);
  if (HOME_UBYTE(((RecordFile *)gSaveManagerHigh.writeRecord)->song.option) != 0) {
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_OPTION_STOPPED);
  } else {
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_STOPPED);
  }
  HideBgLayers_021e1984(home);
}
