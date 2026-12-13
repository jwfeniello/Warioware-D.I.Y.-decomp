/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSongPreview ov012_021e2bc4_usa_SetupPanelState
#define SetSpriteAnimationIndex target_0200aa2c
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 target_0219f010[];  /* byte 0xD3: the song preview plays */
extern MemberCallbackRecord gMakerCallbacks[];
void SetSpriteAnimationIndex(u8 *, int);
}
/* The play button's handler while the song plays (callback table entry 29). */
#define CALLBACK_PLAYING 29
#define PLAYHEAD_FRAME_TIME 0x2000

/* Play button handler: starts the song preview. The button gets the
 * handler for a playing song, the playhead shows its playing sprite. */
extern "C" void StartSongPreview(MicrogameMaker *scene, MakerWidget *control) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
  {
    MemberCallbackRecord selected = gMakerCallbacks[CALLBACK_PLAYING];
    selected.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&control->onPress = selected;
  }
  scene->songState = SONG_PLAYING;
  *(u8 *)(target_0219f010 + 0xd3) = 1;
  scene->songWidgets[SONG_PLAYHEAD].flags2C = (scene->songWidgets[SONG_PLAYHEAD].flags2C & ~MAKER_BIT2C_4);
  SetSpriteAnimationIndex(scene->songWidgets[SONG_PLAYHEAD].image, SONG_PLAYHEAD_PLAYING);
  scene->songWidgets[SONG_PLAYHEAD].imageFrameTime = PLAYHEAD_FRAME_TIME;
}
