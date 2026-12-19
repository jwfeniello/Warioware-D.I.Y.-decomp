/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCrateDoorAnimation ov005_021ed19c_usa_reverse_pairs
#define SetSpriteAnimationIndex target_0200aa2c
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];
extern int gCenterCrateOwner;
void SetSpriteAnimationIndex(void *, short);

/* The crate's doors open: starts their animation (your crates and a friend's
 * look different) and waits for its end with the screen locked. */
void StartCrateDoorAnimation(CenterScene *scene) {
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;

    short animation;
    int door;

    door = 0;
    do {
        if (gCenterCrateOwner == CENTER_CRATE_OWN) {
            animation = 138;
        } else {
            animation = 141;
        }
        SetSpriteAnimationIndex(((door + CENTER_CARD_DOORS) * sizeof(MenuSprite)) +
                                    (int)((void *)scene->cards) + 0xC8, animation);
        door += 1;
    } while (door < CENTER_CRATE_RECORDS);
    scene->timer = 0;
    step = gCenterSteps[CENTER_STEP_FINISH_CRATE_DOOR_ANIMATION];
    step.adjust = step.adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
}
