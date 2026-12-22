typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern SceneCallback gMakerCallbacks[], gNoCallback;
extern u8 gSaveManagerHigh[], gMakerWorkGame[];
unsigned short GetFreeObjectTileCount(u8 *game);
int CountArtBlocks(u8 *game, int object, int animation);
void ShowPromptSingleA(void *scene, SceneCallback onClose, SceneCallback onFirst),
    ShowButtonStateAndPlaySound(void *scene, void *button, int, int, int);
}

/* Prompt text: first BG1 character (SetLargePromptLayoutMessage). */
#define PROMPT_TEXT_TILE 0x260

/* The animation chooser's OK button: when the marked animations fit in
 * the free art capacity of the game being edited, closes the scene's
 * control with input locked and asks "Import <object> from <game>?" next
 * (MAKER_CB_ASK_IMPORT_OBJECT_B); otherwise opens the "not enough points"
 * prompt. */
extern "C" void ConfirmMakerImportAnimations(MicrogameMaker *scene, MakerWidget *button) {
  unsigned short points = GetFreeObjectTileCount(gMakerWorkGame);
  int cost = 0;
  for (int i = 0; i < MAKER_ANIMATIONS; i++)
    if (scene->importAnimations[i])
      cost += CountArtBlocks(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET), gMakerObject, i);
  if (points >= cost) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    MoveDisplayObjectTo(&scene->capacityList, 72, 0, 8, 4);
    SetMotionReverse(&scene->capacityList, 0);
    scene->base.control.flags |= MAKER_LOCKED;
    StartMotionDelay(&scene->base.control, MAKER_ANIMATION_CLOSE);
    SceneCallback done = gMakerCallbacks[MAKER_CB_ASK_IMPORT_OBJECT_B];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.done = done;
    SetMotionReverse(&scene->importAnimationWidgets[IMPORT_ANIMATION_BACK], 0);
  } else {
    PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
    SetLargePromptLayoutMessage(scene, MAKER_MSG_NO_IMPORT_SPACE, &scene->errorPromptTiles, PROMPT_TEXT_TILE);
    SceneCallback onFirst = gMakerCallbacks[MAKER_CB_IMPORT_ERROR_CLOSED_B];
    onFirst.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, gNoCallback, onFirst);
  }
}
