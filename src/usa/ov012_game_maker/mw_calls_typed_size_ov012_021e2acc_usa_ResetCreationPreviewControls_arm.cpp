/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopSongPreview ov012_021e2acc_usa_ResetCreationPreviewControls
#define SetBgLayersVisibility_021e9d74 target_021e9d74
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define SetSpriteAnimationIndex target_0200aa2c
#define PositionSongPreviewCursor target_021e904c
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define gSaveManagerHigh target_021cad24
#define gSound target_020ca010
#define ImportObjectAnimations target_0202f1a8
#define PlayMotionWithCallback target_0200ee5c
#define StartMotionDelay target_0200f274
#define StartDisplayFade target_02012198
#define ResetMenuSoundState target_02005f8c
#define CopyGameBackground target_0202efe4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
/* The scene as C++ sees its callbacks: the table holds member functions
 * of the scene, whose control (a base class at 0x38) runs them; the
 * static_cast from a scene member pointer to a control member pointer
 * lowers the adjustment by SCENE_CALLBACK_ADJUST. */
struct SceneHead {
  u8 base[0x38];
};
struct SceneControl {
  int entry;
};
struct Scene : SceneHead, SceneControl {};
typedef void (Scene::*Action)();
typedef void (SceneControl::*Callback)();
extern "C" {
extern Action gMakerCallbacks[];
extern Callback gNoCallback;
extern u8 gSaveManager[], target_021b5d24[], gSaveWorkBuffer[],
    gSaveManagerHigh[], gMakerImporting, gSound[];
extern int gMakerArtItem, gMakerObject;
void ImportObjectAnimations(u8 *, u8 *, int, int, u8 *),
    PlayMotionWithCallback(u8 *, int, Callback), StartMotionDelay(u8 *, int),
    StartDisplayFade(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}
extern "C" {
void CopyGameBackground(u8 *, u8 *, int, int),
    ShowButtonStateAndPlaySound(u8 *, u8 *, int, int, int), SetEntryAnimation(u8 *, int, int),
    InitTempoTiming(u8 *, int), SetSpriteAnimationIndex(u8 *, int),
    PositionSongPreviewCursor(u8 *), SetBgLayersVisibility_021e9d74(u8 *, int),
    SetControlVisibility(u8 *, int);
/* data_0219f010: byte 0xD3 is set while the song preview plays. */
extern u8 target_0219f010[];
}
/* The play button's handler while stopped (callback table entry 71). */
#define CALLBACK_PLAY 71

/* Stops the song preview (also the play button's handler while it plays,
 * then `button` is the pressed button, else 0): the play button shows its
 * first animation and gets the play handler back, the timing and pass go
 * back to the start, the playhead shows its stopped sprite at the start,
 * SetBgLayersVisibility_021e9d74(scene, 0) runs and the note flashes are
 * hidden. */
extern "C" void StopSongPreview(MicrogameMaker *scene, MakerWidget *button) {
  if (button)
    ShowButtonStateAndPlaySound((u8 *)scene, (u8 *)button, 0, 1, 0);
  SetEntryAnimation((u8 *)&scene->musicButtons[MUSIC_BUTTON_PLAY], 0, 0);
  *(Callback *)&scene->musicButtons[MUSIC_BUTTON_PLAY].onPress = static_cast<Callback>(gMakerCallbacks[CALLBACK_PLAY]);
  scene->songState = SONG_STOPPED;
  target_0219f010[0xd3] = 0;
  InitTempoTiming((u8 *)&scene->songTiming, 0);
  scene->songPass = 0;
  scene->songWidgets[SONG_PLAYHEAD].flags2C |= MAKER_BIT2C_4;
  SetSpriteAnimationIndex(scene->songWidgets[SONG_PLAYHEAD].image, SONG_PLAYHEAD_STOPPED);
  PositionSongPreviewCursor((u8 *)scene);
  SetBgLayersVisibility_021e9d74((u8 *)scene, 0);
  for (int i = SONG_TRACK_FLASH; i <= SONG_DRUM_FLASH; ++i)
    SetControlVisibility((u8 *)&scene->songWidgets[i], 0);
}
