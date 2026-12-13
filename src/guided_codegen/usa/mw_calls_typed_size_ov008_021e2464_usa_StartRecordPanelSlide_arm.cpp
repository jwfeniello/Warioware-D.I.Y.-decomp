/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartGameLengthDemo ov008_021e2464_usa_StartRecordPanelSlide
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
/* A sprite's virtual slot 3, called with 0x4000 (meaning unknown). */
struct MakerMaticSpriteObject {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void set(int);
};
extern "C" {
extern char target_021e63a4[];   /* "Menu/Studio" */
extern char target_021e6524[];   /* "StudioCanvas1.NSCR" */
extern int target_021e37bc[];    /* gMakerMaticLengthFrames */
void LoadTwoResources(char *), LoadScreenTilemap(BgLayer *, char *, int, int),
    SetControlPositionAndRefresh(void *, int, int), SetSpriteAnimationIndex(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(SceneList *, int, int, int, int),
    RestartControlAnimation(SceneList *, unsigned short);
}
/* The scene seen as its second base class, at 0x38 (the receiver of its
 * callbacks); static_cast keeps the null check of the retail code. */
struct First {
  u8 head[56];
};
struct Parent {
  u8 value;
};
struct Scene : First, Parent {};

#define RUNNER_START_X 80
#define RUNNER_Y 104
#define RUNNER_ANIM_START 120

/* Starts the length demonstration (MAKERMATIC_CB_LENGTH_DEMO): draws the
 * canvas frame on sub BG0, puts the runner at its start, sets both mark
 * rows back and scrolls them (the short row 480 pixels in 240 frames, the
 * long one 960 in 480), and runs the length list for the chosen length's
 * frames minus 15; then MAKERMATIC_CB_LENGTH_DEMO_WAIT. */
extern "C" void StartGameLengthDemo(MakerMatic *scene) {
  LoadTwoResources(target_021e63a4);
  LoadScreenTilemap(&gSubBg0, target_021e6524, 0, 0);
  SetControlPositionAndRefresh(&scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER], RUNNER_START_X, RUNNER_Y);
  SetSpriteAnimationIndex(scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER].image, RUNNER_ANIM_START);
  ((MakerMaticSpriteObject *)&scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER])->set(0x4000);
  SetControlPositionAndRefresh(&scene->shortList, 0, 0);
  MoveWidgetToAbsolutePositionAlt(&scene->shortList, MAKERMATIC_SHORT_SCROLL, 0, 240, 1);
  SetControlPositionAndRefresh(&scene->longList, 0, 0);
  MoveWidgetToAbsolutePositionAlt(&scene->longList, MAKERMATIC_LONG_SCROLL, 0, 480, 1);
  scene->lengthList.receiver = (u8 *)static_cast<Parent *>((Scene *)scene);
  RestartControlAnimation(&scene->lengthList, target_021e37bc[scene->length] - 15);
  MAKERMATIC_SET_CALLBACK(scene->lengthList.done, MAKERMATIC_CB_LENGTH_DEMO_WAIT);
}
