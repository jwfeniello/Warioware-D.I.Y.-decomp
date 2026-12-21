#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int, int);
void ShowPromptChoice2(MakerMatic *, int, SceneCallback, SceneCallback,
                                     SceneCallback, SceneCallback, SceneCallback);
void SizePromptToText(MakerMatic *, BgLayer *, int, int, int, int, int, int);
}

/* Press handler of the delete button: asks "Delete this game?" (by kind)
 * in a two-button prompt; its first button runs
 * MAKERMATIC_CB_DELETE_CONFIRMED. */
extern "C" void AskDeleteMakerSlot(MakerMatic *scene, MakerMaticSprite *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  SizePromptToText(scene, &scene->windowFrames[2],
                  GetMessageString(gMessageBank, (gMakerMaticKind + 5) + 0x30000),
                  MAKERMATIC_PROMPT_WIDTH, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND,
                  MAKERMATIC_PROMPT_ROW);
  SceneCallback onYes;
  onYes = gMakerMaticCallbacks[MAKERMATIC_CB_DELETE_CONFIRMED];
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
