/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceLessonAndStartSavingWindow ov016_021e0810_usa_UpdateSceneRecordProgress
#define SetSceneRecordProgress target_0202a4a0
#define GetScenePromptConfig target_0203a2dc
#define GetLessonProgress target_0202a4b4
#define gTutorialScript target_021cc990
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
/* data_021cc990: the lesson (tutorial) state of ov004; ints 56-58 are
 * probably the lesson's kind, its number within the kind and its stage. */
extern "C" {
extern int gTutorialScript[], gShipKind;
extern u8 gSaveManager[];
int GetLessonProgress(u8 *, int, int);
void SetSceneRecordProgress(u8 *, int, int, u8), GetScenePromptConfig(MenuPromptSprite *, int);
}
#define LESSON_KIND 56
#define LESSON_NUMBER 57
#define LESSON_STAGE 58
/* SaveRecord.unlockStage (0x2C31): one byte per unlock. */
struct Flags {
  u8 pad[0x2c31];
  u8 value;
};

/* For a lesson: raises the lesson's progress (SaveRecord 0x0A8B, through
 * Get/SetSceneRecordProgress) to its stage + 2, then by the lesson's kind
 * unlocks what it opens: games the next lesson (progress 1) and unlock
 * 36 + number, records unlock 39 (0x2C58), comics progressFlags[8] (0x2B24)
 * and unlock 40 (0x2C59). Then starts the saving window with the lesson
 * variant. */
extern "C" void AdvanceLessonAndStartSavingWindow(ShipScreen *ship) {
  int *state = gTutorialScript;
  u8 *data = gSaveManager;
  int stage = state[LESSON_STAGE];
  if (GetLessonProgress(data, state[LESSON_KIND], state[LESSON_NUMBER]) < stage + 2)
    SetSceneRecordProgress(data, state[LESSON_KIND], state[LESSON_NUMBER], state[LESSON_STAGE] + 2);
  switch (state[LESSON_KIND]) {
  case SHIP_KIND_GAME:
    if (state[LESSON_NUMBER] < 2 && !GetLessonProgress(data, state[LESSON_KIND], state[LESSON_NUMBER] + 1))
      SetSceneRecordProgress(data, state[LESSON_KIND], state[LESSON_NUMBER] + 1, 1);
    {
      Flags *flags = (Flags *)(data + (state[LESSON_NUMBER] + 36));
      if (!flags->value)
        flags->value = 1;
    }
    break;
  case SHIP_KIND_RECORD:
    if (!data[0x2c58])
      data[0x2c58] = 1;
    break;
  case SHIP_KIND_COMIC:
    if (!data[0x2b24])
      data[0x2b24] = 1;
    if (!data[0x2c59])
      data[0x2c59] = 1;
    break;
  }
  switch (gShipKind) {
  case SHIP_KIND_GAME:
    GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_LESSON);
    break;
  case SHIP_KIND_RECORD:
    GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_LESSON + SHIP_SAVING_KIND_STEP);
    break;
  case SHIP_KIND_COMIC:
    GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_LESSON + 2 * SHIP_SAVING_KIND_STEP);
    break;
  }
}
