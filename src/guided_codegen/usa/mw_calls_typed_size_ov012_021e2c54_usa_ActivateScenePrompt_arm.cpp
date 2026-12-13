/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PauseSongPreview ov012_021e2c54_usa_ActivateScenePrompt
#define SetBgLayersVisibility_021e9d74 target_021e9d74
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
extern u8 target_0219f010[];  /* byte 0xD3: the song preview plays */
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetBgLayersVisibility_021e9d74(u8 *, int);
}
/* The play button's handler while paused (callback table entry 69). */
#define CALLBACK_PAUSED 69

/* Pauses the song preview (the play button's handler while it plays; the
 * test play button calls it too): the button gets the paused handler, the
 * playhead stops (imageF4 cleared) and SetBgLayersVisibility_021e9d74(scene,
 * 0) runs. */
extern "C" void PauseSongPreview(MicrogameMaker *scene, MakerWidget *widget) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)widget, 1, 1, 2);
  MemberCallbackRecord action = gMakerCallbacks[CALLBACK_PAUSED];
  action.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&widget->onPress = action;
  scene->songState = SONG_PAUSED;
  target_0219f010[0xd3] = 0;
  scene->songWidgets[SONG_PLAYHEAD].flags2C |= MAKER_BIT2C_4;
  scene->songWidgets[SONG_PLAYHEAD].imageF4 = 0;
  SetBgLayersVisibility_021e9d74((u8 *)scene, 0);
}
