/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmMakerImportObject ov012_021e4900_usa_Function
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ShowSelectionPromptMessage target_02038ab8
#define GetFreeObjectTileCount target_0203135c
#define GetObjectArtFrameCount target_02031458
#define CountArtBlocks target_02031200
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define CountObjectAnimations target_02031408
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern "C" {
int GetFreeObjectTileCount(void *game);
int GetObjectArtFrameCount(void *game, int object, int animation);
int CountArtBlocks(void *game, int object, int animation);
void SetEntryAnimation(void *control, int animation, int frame);
void EnableButtonAndRefresh(void *button);
void CloseControlIfOpen(void *button);
int CountObjectAnimations(void *game, int object);
void ActivateButtonAndPlaySound(void *scene, void *button, int, int, int);
void SetAnimationActive(void *control, int active);
void MoveWidgetToAbsolutePositionAlt(void *control, int x, int y, int, int);
void RestartControlAnimation(void *control, int animation);
void PlaySoundEffect(void *sound, int effect);
void ShowSelectionPromptMessage(void *scene, int message, void *tiles, int firstTile);
void ShowPromptSingleA(void *scene, SceneCallback onClose, SceneCallback onFirst);

extern u8 *MAKER_GAME_SYMBOL;
extern int gMakerObject;
extern u8 gMakerWorkGame[];
extern SceneCallback gMakerCallbacks[];
extern SceneCallback gNoCallback;
}

/* Prompt text: first BG1 character (ShowSelectionPromptMessage). */
#define PROMPT_TEXT_TILE 0x260

/* Closes the scene's control with input locked; `entry` runs when it has
 * closed. */
#define CLOSE_CONTROL(entry)                                        \
  do {                                                              \
    RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_CLOSE); \
    SceneCallback done = gMakerCallbacks[entry];                    \
    done.adjust -= SCENE_CALLBACK_ADJUST;                           \
    scene->base.control.done = done;                                \
    scene->base.control.flags |= MAKER_LOCKED;                      \
  } while (0)

/* The import picker's OK button: marks for the import ("Gimme") each
 * animation of the chosen object whose art still fits in the free art
 * capacity of the game being edited, counting them in order, and greys out
 * the animation chooser's OK button when none fits. With two or more
 * animations the animation chooser opens next (MAKER_CB_OPEN_ANIMATION_PICKER);
 * with one that fits, the "Import <object> from <game>?" prompt
 * (MAKER_CB_ASK_IMPORT_OBJECT); otherwise all are marked again and the
 * "not enough points" prompt opens. */
extern "C" void ConfirmMakerImportObject(MicrogameMaker *scene, MakerWidget *button) {
  int any;
  int left;
  int i;
  int points;
  int animation;
  u8 **game;
  any = 0;
  for (i = 0; i < MAKER_ANIMATIONS; i++) {
    scene->importAnimations[i] = 0;
  }
  points = GetFreeObjectTileCount(gMakerWorkGame);
  game = &MAKER_GAME_SYMBOL;
  for (animation = 0; animation < MAKER_ANIMATIONS; animation++) {
    if (GetObjectArtFrameCount(*game, gMakerObject, animation) != 0) {
      left = points - CountArtBlocks(*game, gMakerObject, animation);
      if (left >= 0) {
        points = left;
        any = 1;
        scene->importAnimations[animation] = 1;
        SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK], 0, 0);
      }
    }
  }
  if (any) {
    EnableButtonAndRefresh(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK]);
    SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK], 0, 0);
  } else {
    CloseControlIfOpen(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK]);
    SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK], 0, MAKER_BUTTON_VIEW);
  }
  if (CountObjectAnimations(*game, gMakerObject) >= 2) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    SetAnimationActive(&scene->costList, 0);
    MoveWidgetToAbsolutePositionAlt(&scene->capacityList, 8, 0, 8, 4);
    CLOSE_CONTROL(MAKER_CB_OPEN_ANIMATION_PICKER);
  } else if (any) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    MoveWidgetToAbsolutePositionAlt(&scene->capacityList, 0x48, 0, 8, 4);
    SetAnimationActive(&scene->importWidgets[IMPORT_BUTTON_BACK], 0);
    CLOSE_CONTROL(MAKER_CB_ASK_IMPORT_OBJECT);
  } else {
    for (int i = 0; i < MAKER_ANIMATIONS; i++) {
      scene->importAnimations[i] = 1;
    }
    PlaySoundEffect(scene->sound, MAKER_SOUND_ERROR);
    ShowSelectionPromptMessage(scene, MAKER_MSG_NO_IMPORT_SPACE, &scene->errorPromptTiles, PROMPT_TEXT_TILE);
    SceneCallback onFirst = gMakerCallbacks[MAKER_CB_IMPORT_ERROR_CLOSED];
    onFirst.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, gNoCallback, onFirst);
  }
}
