/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveLessonProgress main_0204e84c_usa_ShowSceneProgressPrompt
#define StartSaveJob target_0203a2dc
#define gSaveManager target_021a2d24
#define gEventSceneCallbacks target_020c28d0
#define gLessonSaveJobs target_020b86b4
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptPlain target_020386ec
#define GetLessonProgress target_0202a4b4
#define SetLessonProgress target_0202a4a0
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/canvas.h"
#include "wwdiy/script_commands.h"

#define MESSAGE_SAVING 3           /* "Saving!" */
#define SAVING_FIRST_TILE 0x300
#define SAVING_PICTURE 41          /* of the window's sprite */
#define SOUND_SAVING 88
struct SaveJobs {
  int jobs[3];                     /* StartSaveJob's job, by enum SaveKind */
};
extern "C" {
extern SaveJobs gLessonSaveJobs;
extern u8 gMessageBank[], gSaveManager[];
extern SceneCallback gEventSceneCallbacks[], gNoCallback;
const char *GetMessageString(u8 *banks, int message);
/* (scene, tilemap, text, first character, margins and the area in tiles) */
void SizePromptToText(EventScene *, void *tiles, const char *text, int firstTile, int, int, int, int);
void ShowPromptPlain(EventScene *, MenuPromptSprite *control, SceneCallback onClose);
int GetLessonProgress(u8 *save, int kind, int series);
void SetLessonProgress(u8 *save, int kind, int series, int progress);
void SetSpriteAnimationIndex(u8 *image, int animation);
void StartSaveJob(MenuPromptSprite *sprite, int job);
void PlaySoundEffect(u8 *player, int sound);
}

/* EVENT_CB_SAVE_PROGRESS: the lesson ended and another follows. Opens the window
 * "Saving!" (message 3), raises the lesson progress of the series in the save to
 * the lesson's number + 2, unless it was that far already (probably: the next
 * lesson may be played now), and starts saving. EVENT_CB_SAVED closes the window,
 * and then the stage fades out (EVENT_CB_FADE_AND_LEAVE). */
extern "C" void SaveLessonProgress(EventScene *scene) {
  SaveJobs saves = gLessonSaveJobs;
  const char *text = GetMessageString(gMessageBank, MESSAGE_SAVING);
  SizePromptToText(scene, &scene->promptFrame, text, SAVING_FIRST_TILE, 1, 11, 12, 20);
  SceneCallback close = gEventSceneCallbacks[EVENT_CB_FADE_AND_LEAVE];
  close.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, &scene->savingSprite, close);
  EventScriptState *script = &gTutorialScript;
  int level = script->level;
  if (level + 2 > GetLessonProgress(gSaveManager, script->kind, script->series))
    SetLessonProgress(gSaveManager, script->kind, script->series, (u8)(script->level + 2));
  SetSpriteAnimationIndex(scene->savingSprite.sprite.image, SAVING_PICTURE);
  SceneCallback saved = gEventSceneCallbacks[EVENT_CB_SAVED];
  saved.adjust -= SCENE_CALLBACK_ADJUST;
  scene->savingSprite.sprite.done = saved;
  StartSaveJob(&scene->savingSprite, saves.jobs[script->kind]);
  PlaySoundEffect(scene->base.sounds[0], SOUND_SAVING);
  scene->base.control.step = gNoCallback;
}
