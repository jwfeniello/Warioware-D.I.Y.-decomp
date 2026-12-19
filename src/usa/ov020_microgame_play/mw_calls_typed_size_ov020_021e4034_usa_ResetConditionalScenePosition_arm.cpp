/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPlaySessionIntro ov020_021e4034_usa_ResetConditionalScenePosition
#define LoadSoundGroupIntoHeap target_02005fb0
#define gSound target_020ca010
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
extern unsigned char gSound[]; /* the sound system (FreeSoundDataBuffers) */
void LoadSoundGroupIntoHeap(unsigned char *, int, int);
}

/* The data of music cue n is loaded with LoadSoundGroupIntoHeap(sound,
 * 1 + n % 2, MUSIC_CUE_DATA_FIRST + n): into slots 1 and 2 by turns
 * (LoadRoundSceneData loads the later ones). */
#define MUSIC_CUE_SLOT_FIRST 1
#define MUSIC_CUE_DATA_FIRST 38

/* Starts the session intro (PLAY_STEP_SESSION_INTRO) at time 0, with
 * gamesInLevel at 0, and calls onSessionStart. With PLAY_SET_MUSIC_CUES it
 * first loads the data of the first music cue. Called when a session
 * starts or restarts (ResetSceneTimerAndScroll). */
extern "C" void StartPlaySessionIntro(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES)
    LoadSoundGroupIntoHeap(gSound, MUSIC_CUE_SLOT_FIRST, MUSIC_CUE_DATA_FIRST);
  play->time = 0;
  play->previousTime = 0;
  play->gamesInLevel = 0;
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_SESSION_INTRO);
  scene->onSessionStart();
}
