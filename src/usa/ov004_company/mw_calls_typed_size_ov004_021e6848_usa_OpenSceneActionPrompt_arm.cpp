/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenJobSavingWindow ov004_021e6848_usa_OpenSceneActionPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptPlain target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
/* data_0219f010: byte 0xD3 is set while the saving window is open (also
 * set by ov002, ov006 and main 02044e04); meaning unknown. */
extern u8 target_0219f010[];
extern SceneCallback gNoCallback;
extern SceneCallback gCompanyCallbacks[];
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(CompanyScene *, CompanyTilemap *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
void ShowPromptPlain(CompanyScene *, MenuPromptSprite *, SceneCallback),
    SetSpriteAnimationIndex(void *, int), GetScenePromptConfig(MenuPromptSprite *, int),
    PlaySoundEffect(void *sound, int);
}
#define UNKNOWN_0219F010_D3 0xD3
/* CompanyScene.promptSprite as its type. A local pointer to it compiles
 * differently (kept in a register). */
#define PROMPT_SPRITE(s) ((MenuPromptSprite *)(s)->promptSprite)
/* Its image, as a byte offset into promptSprite: through the cast the
 * address is computed in more steps. */
#define PROMPT_IMAGE ((unsigned long)&((MenuSprite *)0)->image)
/* The prompt sprite's saving animation. */
#define SAVING_ANIMATION 140

/* Opens the saving window ("Saving!") with the prompt sprite's saving
 * animation before a job starts (HandleSceneActionButton, when loading the
 * job left the save dirty); when the animation ends,
 * COMPANY_CALLBACK_SAVED_START_JOB fades out to the job editor. */
extern "C" void OpenJobSavingWindow(CompanyScene *s) {
  int message = GetMessageString(gMessageBank, COMPANY_COMMON_MSG_SAVING);
  SizePromptToText(s, &s->windowTilemap1, message, COMPANY_PROMPT_ARGS);
  ShowPromptPlain(s, PROMPT_SPRITE(s), gNoCallback);
  SetSpriteAnimationIndex(&s->promptSprite[PROMPT_IMAGE], SAVING_ANIMATION);
  GetScenePromptConfig(PROMPT_SPRITE(s), 1);
  SceneCallback next = gCompanyCallbacks[COMPANY_CALLBACK_SAVED_START_JOB];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  PROMPT_SPRITE(s)->sprite.done = next;
  PlaySoundEffect(s->base.sounds[0], COMPANY_SOUND_SAVING);
  target_0219f010[UNKNOWN_0219F010_D3] = 1;
}
