#include "wwdiy/staff_roll.h"

extern "C" {
extern void *gActiveMessageVtable[];
void ConstructDisplayContainer(void *);
void StartSceneBase(StaffRoll *);
void SetupStaffRoll(StaffRoll *);
void SetControlVisibility(void *, int);
void SetSpriteAnimationIndex(unsigned char *, int);
void PlaySoundEffect(unsigned char *, int);
void NNS_SndPlayerSetTrackPan(unsigned char *, int, int);
}

#define HANGER_SUB scene->stageSprites[STAFF_STAGE_HANGER_SUB]
#define HANGER_MAIN scene->stageSprites[STAFF_STAGE_HANGER_MAIN]
#define HANGER_HIT_SUB scene->stageSprites[STAFF_STAGE_HANGER_HIT_SUB]
#define HANGER_HIT_MAIN scene->stageSprites[STAFF_STAGE_HANGER_HIT_MAIN]
#define LEFT_SUB scene->stageSprites[STAFF_STAGE_LEFT_SUB]
#define LEFT_MAIN scene->stageSprites[STAFF_STAGE_LEFT_MAIN]
#define RIGHT_SUB scene->stageSprites[STAFF_STAGE_RIGHT_SUB]

/* Constructor of a caption, a control that holds the glyphs of one line
 * of a credit. */
extern "C" StaffCaption *ConstructStaffCaption(StaffCaption *caption) {
  ConstructDisplayContainer(caption);
  caption->vtable = gActiveMessageVtable;
  caption->unknownD8 = 0;
  return caption;
}

/* The scene's start: the base's setup, then the staff roll's own. */
extern "C" void StartStaffRoll(StaffRoll *scene) {
  StartSceneBase(scene);
  SetupStaffRoll(scene);
}

/* Moves a sprite. */
extern "C" void SetStaffSpritePosition(volatile MenuSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* Press handler of the hanging figure: shows its poked sprites and plays
 * the poke sound, panned to where the figure hangs. The third poke (no
 * pokes left) makes it fall; UpdateSlidingScenePanels runs the fall. */
extern "C" void PokeHangingFigure(StaffRoll *scene) {
  SetControlVisibility(&HANGER_SUB, 0);
  SetControlVisibility(&HANGER_MAIN, 0);
  SetControlVisibility(&HANGER_HIT_SUB, 1);
  SetControlVisibility(&HANGER_HIT_MAIN, 1);
  if (scene->hangPokesLeft != 0) {
    PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_POKE);
    int pan = HANGER_HIT_SUB.x - 128;
    if (pan < -128)
      pan = -128;
    if (pan > 127)
      pan = 127;
    NNS_SndPlayerSetTrackPan(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_FULL_TRACKS, pan);
  }
  --scene->hangPokesLeft;
}

/* The sprite animation of a creature that holds a name, by
 * its kind (enum StaffKind). */
extern "C" int GetStaffCreatureAnimation(StaffRoll *, int kind) {
  if (kind == STAFF_KIND_BIG)
    return STAFF_ANIM_CREATURE + STAFF_KIND_BIG;
  if (kind == STAFF_KIND_GUARDED)
    return STAFF_ANIM_CREATURE + STAFF_KIND_GUARDED;
  return (short)(kind + STAFF_ANIM_CREATURE);
}

/* Lets the figure hang down between the screens, as at the start of each
 * section: the stage's edges change to their hanging pictures and the
 * figure, not yet poked, starts at the top. */
extern "C" void LowerHangingFigure(StaffRoll *scene) {
  SetSpriteAnimationIndex(LEFT_SUB.image, STAFF_ANIM_STAGE_LEFT_HANGING);
  SetSpriteAnimationIndex(LEFT_MAIN.image, STAFF_ANIM_STAGE_LEFT_HANGING);
  SetSpriteAnimationIndex(RIGHT_SUB.image, STAFF_ANIM_STAGE_RIGHT_HANGING);
  SetSpriteAnimationIndex(HANGER_SUB.image, STAFF_ANIM_HANGER);
  HANGER_SUB.x = STAFF_HANGER_X;
  SetControlVisibility(&HANGER_SUB, 1);
  SetSpriteAnimationIndex(HANGER_MAIN.image, STAFF_ANIM_HANGER);
  HANGER_MAIN.x = STAFF_HANGER_X;
  SetControlVisibility(&HANGER_MAIN, 1);
  SetSpriteAnimationIndex(HANGER_HIT_SUB.image, STAFF_ANIM_HANGER_HIT);
  HANGER_HIT_SUB.x = STAFF_HANGER_X;
  SetControlVisibility(&HANGER_HIT_SUB, 0);
  SetSpriteAnimationIndex(HANGER_HIT_MAIN.image, STAFF_ANIM_HANGER_HIT);
  HANGER_HIT_MAIN.x = STAFF_HANGER_X;
  SetControlVisibility(&HANGER_HIT_MAIN, 0);
  scene->hangActive = 1;
  scene->hangReturning = 0;
  scene->hangFrames = 0;
  scene->hangDrop = 0;
  scene->hangPokesLeft = STAFF_HANGER_POKES;
}

/* Takes the figure away again, unless it has been knocked down and is
 * still falling. */
extern "C" void RaiseHangingFigure(StaffRoll *scene) {
  if (scene->hangPokesLeft > 0) {
    SetSpriteAnimationIndex(LEFT_SUB.image, STAFF_ANIM_STAGE_LEFT);
    SetSpriteAnimationIndex(LEFT_MAIN.image, STAFF_ANIM_STAGE_LEFT);
    SetSpriteAnimationIndex(RIGHT_SUB.image, STAFF_ANIM_STAGE_RIGHT);
    SetControlVisibility(&HANGER_SUB, 0);
    SetControlVisibility(&HANGER_MAIN, 0);
    SetControlVisibility(&HANGER_HIT_SUB, 0);
    SetControlVisibility(&HANGER_HIT_MAIN, 0);
    scene->hangActive = 0;
    scene->hangReturning = 0;
    scene->hangFrames = 0;
    scene->hangDrop = 0;
    scene->hangPokesLeft = STAFF_HANGER_POKES;
  }
}
