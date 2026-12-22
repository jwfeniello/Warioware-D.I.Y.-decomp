#include "wwdiy/factory_settings.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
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
