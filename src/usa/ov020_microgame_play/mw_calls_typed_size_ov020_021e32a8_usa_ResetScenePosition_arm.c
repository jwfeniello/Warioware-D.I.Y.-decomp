/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPlayIntro ov020_021e32a8_usa_ResetScenePosition
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* MicrogamePlayScene::startIntro, the virtual slot this C source calls
 * through the vtable. */
#define PLAY_SLOT_START_INTRO 44
typedef void (*PlaySlot)(MicrogamePlay *);

/* Starts the intro: time 0, step PLAY_STEP_INTRO (which waits for
 * introDone), and the scene's startIntro hook. Called by
 * ConfigureSceneDisplay outside the set modes, and at the end of the set
 * intro. */
void StartPlayIntro(MicrogamePlay *play) {
  play->time = 0;
  play->previousTime = 0;
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_INTRO);
  ((PlaySlot)play->vtable[PLAY_SLOT_START_INTRO])(play);
}
