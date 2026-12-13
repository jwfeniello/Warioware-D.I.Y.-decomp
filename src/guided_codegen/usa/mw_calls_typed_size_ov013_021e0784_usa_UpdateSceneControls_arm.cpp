/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordPlayback ov013_021e0784_usa_UpdateSceneControls
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define UpdateAnimationTimer target_0200d814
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

/* The play button: its next press pauses (HOME_HANDLER_PAUSE); sets the
 * busy flag, starts the song and shows the playing playhead. */
extern "C" void StartRecordPlayback(RecordHome *home,
                                                       RecordHomeSprite *button) {
  ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  {
    SceneCallback onPress = gRecordHomeHandlers[HOME_HANDLER_PAUSE];
    onPress.adjust -= SCENE_CALLBACK_ADJUST;
    button->press = onPress;
  }
  target_0219f010[HOME_SYSTEM_BUSY] = 1;
  home->playing = 1;
  UpdateAnimationTimer(home->topSprites[HOME_TOP_PLAYHEAD].motion);
  if (HOME_UBYTE(((RecordFile *)gSaveManagerHigh.writeRecord)->song.option) != 0) {
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_OPTION_PLAYING);
  } else {
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_PLAYHEAD].image, HOME_PLAYHEAD_PLAYING);
  }
}
