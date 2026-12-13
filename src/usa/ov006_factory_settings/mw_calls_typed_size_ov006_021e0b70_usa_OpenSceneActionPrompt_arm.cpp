/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EraseAllSaveData ov006_021e0b70_usa_OpenSceneActionPrompt
#define ResetSaveDataAndMarkDirty target_0202876c
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptPlain target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/factory_settings.h"
#include "wwdiy/save.h"
typedef unsigned char u8;
extern "C" {
/* data_0219f010: byte 0xD3 is also set by ov002 and main 02044e04;
 * meaning unknown. */
extern u8 target_0219f010[];
extern SaveManager gSaveManager;
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(FactoryScene *, void *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
void ResetSaveDataAndMarkDirty(SaveManager *),
    ShowPromptPlain(FactoryScene *, MenuPromptSprite *, SceneCallback),
    SetSpriteAnimationIndex(void *, int), GetScenePromptConfig(MenuPromptSprite *, int),
    PlaySoundEffect(void *sound, int);
}
#define UNKNOWN_0219F010_D3 0xD3

/* Erases all save data (ResetSaveDataAndMarkDirty) once the timing game was
 * won: shows FACTORY_MSG_ERASED in a prompt with the prompt sprite, whose
 * animation end runs FACTORY_STEP_AFTER_ERASE. */
extern "C" void EraseAllSaveData(FactoryScene *scene) {
  int message = GetMessageString(gMessageBank, FACTORY_MSG_ERASED);
  SizePromptToText(scene, scene->windowFrames[1], message, 768, 1, MENU_PROMPT_OPEN_SOUND,
                   MENU_PROMPT_CLOSE_SOUND, PROMPT_BUTTON_RISE);
  ShowPromptPlain(scene, &scene->promptSprite, gNoCallback);
  ResetSaveDataAndMarkDirty(&gSaveManager);
  SetSpriteAnimationIndex(scene->promptSprite.sprite.image, FACTORY_ERASED_ANIMATION);
  GetScenePromptConfig(&scene->promptSprite, 1);
  SceneCallback next = gFactorySteps[FACTORY_STEP_AFTER_ERASE];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  scene->promptSprite.sprite.done = next;
  PlaySoundEffect(scene->base.sounds[0], FACTORY_SOUND_ERASED);
  target_0219f010[UNKNOWN_0219F010_D3] = 1;
}
