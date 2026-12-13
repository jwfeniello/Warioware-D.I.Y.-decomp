/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmMakerImportAnimations ov012_021e4f44_usa_CheckSelectedSlotsCapacity
#define ShowSelectionPromptMessage target_02038ab8
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define GetFreeObjectTileCount target_0203135c
#define CountArtBlocks target_02031200
#define PlaySoundEffect target_02005ba4
#define ShowPromptSingleA target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern SceneCallback gMakerCallbacks[], gNoCallback;
extern u8 gSaveManagerHigh[], gMakerWorkGame[];
extern int gMakerObject;
unsigned short GetFreeObjectTileCount(u8 *game);
int CountArtBlocks(u8 *game, int object, int animation);
void PlaySoundEffect(void *sound, int effect),
    ShowSelectionPromptMessage(void *scene, int message, void *tiles, int firstTile),
    ShowPromptSingleA(void *scene, SceneCallback onClose, SceneCallback onFirst),
    ActivateButtonAndPlaySound(void *scene, void *button, int, int, int),
    RestartControlAnimation(void *control, int animation),
    MoveWidgetToAbsolutePositionAlt(void *control, int x, int y, int, int),
    SetAnimationActive(void *control, int active);
}

/* Prompt text: first BG1 character (ShowSelectionPromptMessage). */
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
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    MoveWidgetToAbsolutePositionAlt(&scene->capacityList, 72, 0, 8, 4);
    SetAnimationActive(&scene->capacityList, 0);
    scene->base.control.flags |= MAKER_LOCKED;
    RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_CLOSE);
    SceneCallback done = gMakerCallbacks[MAKER_CB_ASK_IMPORT_OBJECT_B];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.done = done;
    SetAnimationActive(&scene->importAnimationWidgets[IMPORT_ANIMATION_BACK], 0);
  } else {
    PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
    ShowSelectionPromptMessage(scene, MAKER_MSG_NO_IMPORT_SPACE, &scene->errorPromptTiles, PROMPT_TEXT_TILE);
    SceneCallback onFirst = gMakerCallbacks[MAKER_CB_IMPORT_ERROR_CLOSED_B];
    onFirst.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, gNoCallback, onFirst);
  }
}
