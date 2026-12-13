/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateHangingFigure ov011_021e2804_usa_UpdateSlidingScenePanels
#define SetControlVisibility target_0200ea20
#define RaiseHangingFigure target_021e2aa8
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void RaiseHangingFigure(StaffRoll *), SetSpriteAnimationIndex(unsigned char *, int),
    SetControlVisibility(MenuSprite *, int);
}

#define HANGER_SUB scene->stageSprites[STAFF_STAGE_HANGER_SUB]
#define HANGER_MAIN scene->stageSprites[STAFF_STAGE_HANGER_MAIN]
#define HANGER_HIT_SUB scene->stageSprites[STAFF_STAGE_HANGER_HIT_SUB]
#define HANGER_HIT_MAIN scene->stageSprites[STAFF_STAGE_HANGER_HIT_MAIN]

/* Runs the hanging figure each frame while it is active. Coming back
 * (hangReturning, only in sequence steps 4-7) it moves right one pixel a
 * frame until x STAFF_HANGER_X, then goes away (RaiseHangingFigure)
 * with its pokes reset. Otherwise, with pokes left, it drops in, bobs and
 * pulls back up over 94 frames (hangDrop by hangFrames); knocked down it
 * falls STAFF_HANGER_FALL pixels a frame, and once below the main screen
 * it is put back at STAFF_HANGER_START_X, unpoked, to come back. Each
 * sprite pair spans the two screens: the sub part at hangDrop + 144, the
 * main part at hangDrop - 48. */
extern "C" void UpdateHangingFigure(StaffRoll *scene) {
  if (!scene->hangActive)
    return;
  if (scene->hangReturning) {
    if ((unsigned)(scene->sequence.step - STAFF_ROLL_SECTION) > STAFF_ROLL_KEEP_PLAYING - STAFF_ROLL_SECTION)
      return;
    ++HANGER_SUB.x;
    ++HANGER_MAIN.x;
    ++HANGER_HIT_SUB.x;
    ++HANGER_HIT_MAIN.x;
    if (HANGER_SUB.x >= STAFF_HANGER_X) {
      HANGER_SUB.x = STAFF_HANGER_X;
      HANGER_MAIN.x = STAFF_HANGER_X;
      HANGER_HIT_SUB.x = STAFF_HANGER_X;
      HANGER_HIT_MAIN.x = STAFF_HANGER_X;
      scene->hangReturning = 0;
      scene->hangPokesLeft = STAFF_HANGER_POKES;
      RaiseHangingFigure(scene);
    }
    return;
  }
  ++scene->hangFrames;
  if (scene->hangPokesLeft > 0) {
    if (scene->hangFrames <= 11)
      scene->hangDrop = 0;
    else if (scene->hangFrames <= 14)
      scene->hangDrop = 24;
    else if (scene->hangFrames <= 17)
      scene->hangDrop = 48;
    else if (scene->hangFrames <= 22)
      scene->hangDrop = 64;
    else if (scene->hangFrames <= 27)
      scene->hangDrop = 72;
    else if (scene->hangFrames <= 37)
      scene->hangDrop = 64;
    else if (scene->hangFrames <= 47)
      scene->hangDrop = 72;
    else if (scene->hangFrames <= 57)
      scene->hangDrop = 64;
    else if (scene->hangFrames <= 87)
      scene->hangDrop = 72;
    else if (scene->hangFrames <= 90)
      scene->hangDrop = 48;
    else if (scene->hangFrames <= 93)
      scene->hangDrop = 24;
    else
      scene->hangDrop = 0;
  } else {
    SetSpriteAnimationIndex(HANGER_HIT_MAIN.image, STAFF_ANIM_HANGER_HIT);
    scene->hangDrop += STAFF_HANGER_FALL;
  }
  HANGER_SUB.y = scene->hangDrop + STAFF_HANGER_SUB_Y;
  HANGER_MAIN.y = scene->hangDrop + STAFF_HANGER_MAIN_Y;
  HANGER_HIT_SUB.y = scene->hangDrop + STAFF_HANGER_SUB_Y;
  HANGER_HIT_MAIN.y = scene->hangDrop + STAFF_HANGER_MAIN_Y;
  if (HANGER_MAIN.y >= STAFF_HANGER_GONE_Y) {
    HANGER_SUB.x = STAFF_HANGER_START_X;
    HANGER_SUB.y = STAFF_HANGER_SUB_Y;
    HANGER_MAIN.x = STAFF_HANGER_START_X;
    HANGER_MAIN.y = STAFF_HANGER_MAIN_Y;
    HANGER_HIT_SUB.x = STAFF_HANGER_START_X;
    HANGER_HIT_SUB.y = STAFF_HANGER_SUB_Y;
    HANGER_HIT_MAIN.x = STAFF_HANGER_START_X;
    HANGER_HIT_MAIN.y = STAFF_HANGER_MAIN_Y;
    SetControlVisibility(&HANGER_SUB, 1);
    SetControlVisibility(&HANGER_MAIN, 1);
    SetControlVisibility(&HANGER_HIT_SUB, 0);
    SetControlVisibility(&HANGER_HIT_MAIN, 0);
    scene->hangReturning = 1;
  }
}
