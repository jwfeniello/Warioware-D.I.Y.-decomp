/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeIntroSpriteLayout ov000_021e15a0_usa_InitializeIntroSpriteLayout
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define SetSpritePosition_021e0834 target_021e0834
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned char u8;
/* A sprite's layout record (data_ov000_021e2110, 64 bytes each). */
struct Layout {
  short id, x, y, unused, frame;
  u8 pad[54];
};
/* OAM attribute 2 of a sprite (SceneSprite.attributes). */
struct ObjAttr {
  unsigned short low : 10, priority : 2, high : 4;
};
extern "C" {
extern const Layout target_021e2110[];
void SetControlVisibility(void *, int), UpdateAnimationTimer(u8 *),
    SetSpritePosition_021e0834(SceneSprite *, short, short),
    SetSpriteAnimationIndex(u8 *, int);
}
/* A control's position (x and y at 0x14 and 0x16), which SceneList pads. */
#define LIST_X(list) (*(short *)((u8 *)&(list) + 0x14))
#define LIST_Y(list) (*(short *)((u8 *)&(list) + 0x16))
/* The position of a sprite's motion (SceneSprite.motion + 0x14). */
#define MOTION_X(sprite) (*(short *)((sprite)->motion + 0x14))
#define MOTION_Y(sprite) (*(short *)((sprite)->motion + 0x16))
#define PRIORITY(sprite) (((ObjAttr *)&(sprite).attributes)->priority)

/* Puts the actors back to their start: shows the actor list at (0, 0),
 * resets each actor's motion, places it and sets its animation from its
 * layout record and hides it; gives actor 0 priority 3 and the title
 * actors 27 and 29-32 priority 2, and hides the captions. */
extern "C" void InitializeIntroSpriteLayout(TitleScreen *title) {
  SetControlVisibility(&title->actorList, 1);
  LIST_X(title->actorList) = 0;
  LIST_Y(title->actorList) = 0;
  for (int i = 0; i < TITLE_ACTORS; ++i) {
    SceneSprite *w = &title->actors[i];
    MOTION_X(w) = 0;
    MOTION_Y(w) = 0;
    UpdateAnimationTimer(w->motion);
    SetSpritePosition_021e0834(w, target_021e2110[i].x, target_021e2110[i].y);
    SetSpriteAnimationIndex(w->image, target_021e2110[i].frame);
    SetControlVisibility(w, 0);
  }
  PRIORITY(title->actors[0]) = 3;
  PRIORITY(title->actors[29]) = 2;
  PRIORITY(title->actors[27]) = 2;
  PRIORITY(title->actors[30]) = 2;
  PRIORITY(title->actors[31]) = 2;
  PRIORITY(title->actors[32]) = 2;
  SetControlVisibility(&title->captions[0], 0);
  SetControlVisibility(&title->captions[1], 0);
}
