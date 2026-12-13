/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskEraseAllDataAgain ov006_021e0600_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
/* Probably sizes the prompt window to the message and draws it; the
 * last arguments are the open and close sounds and the button rise. */
void SizePromptToText(FactoryScene *, void *frame, u8 *message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
void ShowPromptChoice2(FactoryScene *, int, SceneCallback, SceneCallback,
                                     SceneCallback, SceneCallback, SceneCallback);
}

/* Prompt layout shared by the screen's prompts. */
#define PROMPT_FIRST_TILE 768

/* FACTORY_STEP_ASK_ERASE_AGAIN: asks the second erase question; its
 * answer opens the timing game (FACTORY_STEP_OPEN_ERASE_GAME). */
extern "C" void AskEraseAllDataAgain(FactoryScene *scene) {
  SizePromptToText(scene, scene->windowFrames[1],
                  GetMessageString(gMessageBank, FACTORY_MSG_ERASE_ASK_AGAIN), PROMPT_FIRST_TILE, 1,
                  MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, PROMPT_BUTTON_RISE);
  SceneCallback next;
  next = gFactorySteps[FACTORY_STEP_OPEN_ERASE_GAME];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, 0, next, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
