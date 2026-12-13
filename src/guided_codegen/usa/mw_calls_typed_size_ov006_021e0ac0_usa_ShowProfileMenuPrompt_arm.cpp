/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEraseResult ov006_021e0ac0_usa_ShowProfileMenuPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define EraseAllSaveData target_021e0b70
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(FactoryScene *, void *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise),
    ShowPromptSingleA(FactoryScene *, SceneCallback, SceneCallback),
    EraseAllSaveData(FactoryScene *, FactorySprite *);
}

/* FACTORY_STEP_ERASE_RESULT, when the timing game's prompt has closed:
 * erases the save data if the game was won, else says that nothing was
 * erased. */
extern "C" void ShowEraseResult(FactoryScene *scene, FactorySprite *button) {
  if (scene->eraseConfirmed)
    EraseAllSaveData(scene, button);
  else {
    int message = GetMessageString(gMessageBank, FACTORY_MSG_NOT_ERASED);
    SizePromptToText(scene, scene->windowFrames[1], message, 768, 1, MENU_PROMPT_OPEN_SOUND,
                     MENU_PROMPT_CLOSE_SOUND, PROMPT_BUTTON_RISE);
    SceneCallback none = gNoCallback;
    ShowPromptSingleA(scene, none, gNoCallback);
  }
}
