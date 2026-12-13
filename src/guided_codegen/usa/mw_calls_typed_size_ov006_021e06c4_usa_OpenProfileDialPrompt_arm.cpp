/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEraseTimingGame ov006_021e06c4_usa_OpenProfileDialPrompt
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptLayout target_02038880
#define ShowPromptPlain target_020386ec
/* NAMES END */
#include "wwdiy/factory_settings.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(FactoryScene *, FactorySprite *, int, int, int);
/* Probably the window (x, y, width, height) and text area in tiles, then
 * the frame, the message and its first tile, three button settings and
 * the open and close sounds. */
void SetPromptLayout(FactoryScene *, int x, int y, int width, int height, int textX,
                     int textY, int textWidth, int textHeight, void *frame, int message,
                     int firstTile, int, int, int, int openSound, int closeSound),
    ShowPromptPlain(FactoryScene *, SceneList *, SceneCallback),
    UpdateAnimationTimer(void *motion),
    StartWidgetMotionDefault(void *motion, int time, int, int x, int y, int);
}

/* FACTORY_STEP_OPEN_ERASE_GAME: opens a prompt window that holds eraseList,
 * the timing game, whose closing runs FACTORY_STEP_ERASE_RESULT. The piece
 * (eraseSprites[1]) goes back to its place and the target to FACTORY_ERASE_TARGET_X, where it
 * swings FACTORY_ERASE_SWING pixels each way in a 120-frame loop; the
 * button is unlocked. */
extern "C" void OpenEraseTimingGame(FactoryScene *scene) {
  int message = GetMessageString(gMessageBank, FACTORY_MSG_ERASE_GAME);
  SetPromptLayout(scene, 7, 3, 18, 18, 10, 5, 12, 6, scene->windowFrames[1], message, 768, 0, 1, 2,
                  MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND);
  SceneCallback next = gFactorySteps[FACTORY_STEP_ERASE_RESULT];
  next.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, &scene->eraseList, next);
  UpdateAnimationTimer(scene->eraseSprites[1].motion);
  scene->eraseSprites[1].motionX = 0;
  scene->eraseSprites[1].motionY = 0;
  ActivateButtonAndPlaySound(scene, &scene->eraseSprites[2], 0, 0, 0);
  scene->eraseSprites[2].x = FACTORY_ERASE_TARGET_X;
  scene->eraseSprites[2].unknownDE = 0;
  u8 *swing = scene->eraseSprites[2].motion;
  if (swing) {
    UpdateAnimationTimer(swing);
    StartWidgetMotionDefault(swing, 0, -1, 0, 0, 1);
    StartWidgetMotionDefault(swing, 30, -1, FACTORY_ERASE_SWING, 0, 1);
    StartWidgetMotionDefault(swing, 90, -1, -FACTORY_ERASE_SWING, 0, 1);
    StartWidgetMotionDefault(swing, 120, -1, 0, 0, 1);
    swing[8] |= 2;                 /* motionFlags: loop */
  }
  scene->eraseSprites[0].flags &= ~SCENE_CONTROL_LOCKED;
}
