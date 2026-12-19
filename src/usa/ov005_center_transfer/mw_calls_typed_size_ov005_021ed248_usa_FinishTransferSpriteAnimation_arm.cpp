/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishCrateDoorAnimation ov005_021ed248_usa_FinishTransferSpriteAnimation
#define SetCenterStep target_021fc004
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define MarkControl target_022026c4
/* NAMES END */
#include "wwdiy/center.h"
/* NitroSystem's animation data: a sequence and its frames. */
struct Frame {
    unsigned short index, data, duration, reserved;
};
struct Sequence {
    unsigned short count, pad;
    int reserved[2];
    Frame *frames;
};
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern int gCenterCrateKind, gCenterCrateSlot;
int CanRunStep(CenterScene *);
Sequence *NNS_G2dGetAnimSequenceByIdx(void *, int);
void SetCenterStep(CenterScene *, int, SceneCallback),
    MarkControl(CenterScene *, MenuSprite *);
}

/* Waits until the doors are open (the length of their animation), then
 * unlocks the screen and puts the red frame on the selected slot. */
extern "C" void FinishCrateDoorAnimation(CenterScene *scene) {
    if (!CanRunStep(scene))
        return;
    MenuSprite *door = &CENTER_ARRAY(scene, MenuSprite, cards)[CENTER_CARD_DOORS];
    /* image + 0x1C the animation bank, image + 0x78 the animation's index */
    Sequence *sequence = NNS_G2dGetAnimSequenceByIdx(*(void **)(door->image + 0x1c),
                                           *(unsigned short *)(door->image + 0x78));
    unsigned total = 0;
    unsigned i = 0;
    unsigned n = sequence->count;
    for (; i < n; i++)
        total += sequence->frames[i].duration;
    if ((unsigned)scene->timer < total)
        return;
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    MarkControl(scene, CENTER_ARRAY(scene, MenuSprite, cards) +
                                          ((gCenterCrateKind + CENTER_CARD_DOORS) + gCenterCrateSlot * 3));
    SceneCallback step = gCenterSteps[CENTER_STEP_UPDATE_CRATE_PAGE_2];
    step.adjust -= SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
}
