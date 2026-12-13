/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeavePlayScene ov020_021e40cc_usa_CommitSceneProgress
#define PlaySoundEffectAlt target_02005bb0
#define ReturnToPreviousScene target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
#define gLid target_021a2b3c
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
extern "C" {
/* data_021a2b3c, the object InitLidCallbacks gets at start-up. */
extern unsigned char gLid[];
extern SaveManager gSaveManager;
extern u8 gSaveMenuEntryState[MENU_ENTRIES];
extern SaveManagerHigh gSaveManagerHigh;
void ReturnToPreviousScene(void *), PlaySoundEffectAlt(unsigned char *, int),
    CommitSaveWithWorkerSync(SaveManager *);
}

/* Byte 5 of data_021a2b3c, bit 6: cleared while the scene is paused and
 * set again on resume and here (meaning unknown). */
#define LID_STATE_BYTE 5
#define LID_STATE_PLAYING 0x40
/* SaveRecord.menuEntryState of a cleared entry. */
#define MENU_ENTRY_CLEARED 2

/* Step PLAY_STEP_LEAVE (and PLAY_STEP_LEAVE_AFTER_FADE): leaves the scene.
 * Flags the scene's manager (ReturnToPreviousScene), stops the two music
 * players and the effect sounds, and in the set modes marks the menu entry
 * gPlaySet cleared (state 2). In PLAY_MODE_SETS that marks the save dirty
 * when it changes, and a dirty save is written (CommitSaveWithWorkerSync)
 * in every mode but PLAY_MODE_SETS_TO_BOSS. */
extern "C" void LeavePlayScene(MicrogamePlay *play) {
  ReturnToPreviousScene(play->manager);
  gLid[LID_STATE_BYTE] |= LID_STATE_PLAYING;
  PlaySoundEffectAlt(play->music, 0);
  PlaySoundEffectAlt(play->music2, 0);
  PlaySoundEffectAlt(play->effectSounds, 0);
  int mode = gPlayMode;
  if (mode == PLAY_MODE_SETS) {
    /* Through locals: indexing the global directly compiles differently. */
    int index = gPlaySet;
    u8 *state = gSaveMenuEntryState;
    if (state[index] != MENU_ENTRY_CLEARED) {
      state[index] = MENU_ENTRY_CLEARED;
      gSaveManagerHigh.dirty = 1;
    }
  } else if (mode == PLAY_MODE_SETS_TO_BOSS)
    gSaveMenuEntryState[gPlaySet] = MENU_ENTRY_CLEARED;
  if (mode != PLAY_MODE_SETS_TO_BOSS && gSaveManagerHigh.dirty)
    CommitSaveWithWorkerSync(&gSaveManager);
}
