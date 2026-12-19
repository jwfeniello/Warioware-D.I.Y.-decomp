/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCarriers ov005_021fc8ec_usa_SelectTransferDialogSprites_v0
#define IsInStore target_021ea9f4
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateSpriteImageMatrix target_0200a90c
#define JumpObjectMotionToStart target_0200e47c
#define SetMotionReverse target_0200ee2c
#define PlayCenterSoundLater target_02201d50
/* NAMES END */
#include "wwdiy/center_exchange.h"
// NOTE: `firstUsed` is only assigned in case 8 and is otherwise read uninitialized.
// This reproduces retail byte-for-byte (the register CodeWarrior allocates for it
// holds a leftover value on the other paths).
typedef unsigned char u8;
struct Pair {
    int ids[2];
};
struct Widget {
    u8 body[0x170];
};
struct Flags {
    u8 flip : 1;
};
extern "C" {
extern const Pair target_022038e0[];   /* [24]: {-1, -1} */
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, int),
    UpdateSpriteImageMatrix(void *), JumpObjectMotionToStart(void *), SetMotionReverse(void *, int),
    PlayCenterSoundLater(u8 *scene, int sound, int delay, int needsWindow);
int IsInStore(u8 *);
}
/* CenterScene offsets; the scene comes in as bytes. */
#define CARRIERS 0x26610
#define CARRIER_LIST 0x26538

/* Shows the little figures that act in a window while a product moves, and
 * returns their list, which the window is shown with. `scenario` chooses one
 * or two of the 12 (CenterScene.carriers; the odd ones of a pair are the
 * NinSoft Store's copies) and whether they are mirrored: e.g. 1 and 5 take a
 * product away, 11 shows two with a sound 22 frames later. 0 hides them all. */
extern "C" u8 *ShowCarriers(u8 *scene, int scenario) {
    int firstUsed;
    int first;
    u8 *figure;
    u8 flip;
    unsigned i;
    flip = 0;
    Pair figures = target_022038e0[24];
    for (first = 0; first < 12; first++)
        SetControlVisibility(&((Widget *)(scene + CARRIERS))[first], 0);
    switch (scenario) {
    case 0:
        return 0;
    case 1:
        figures.ids[0] = IsInStore(scene) ? 1 : 0;
        break;
    case 2:
        figures.ids[0] = 2;
        break;
    case 3:
        figures.ids[0] = 2;
        flip = 1;
        break;
    case 4:
        figures.ids[0] = 3;
        break;
    case 5:
        figures.ids[0] = IsInStore(scene) ? 5 : 4;
        break;
    case 6:
        figures.ids[0] = 7;
        flip = 1;
        break;
    case 7:
        figures.ids[0] = 6;
        break;
    case 8:
        figures.ids[firstUsed = 0] = 6;
        flip = 1;
        break;
    case 9:
        figures.ids[0] = 3;
        flip = 1;
        break;
    case 10:
        figures.ids[0] = 7;
        break;
    case 11:
        figures.ids[0] = IsInStore(scene) ? 11 : 10;
        figures.ids[1] = IsInStore(scene) ? 9 : 8;
        PlayCenterSoundLater(scene, 312, 22, 1);
        break;
    }
    for (i = firstUsed; i < 2; i++) {
        int id = figures.ids[i];
        if (id >= 0) {
            figure = ((Widget *)(scene + CARRIERS))[id].body;
            SetControlVisibility(figure, 1);
            u8 *image = figure + 0xc8;
            SetSpriteAnimationIndex(image, *(short *)(image + 0x78)); /* start it again */
            if (i == 0) {
                ((Flags *)(image + 0x17))->flip = flip;
                *(int *)(image + 12) = flip ? -4096 : 4096;
                *(int *)(image + 16) = 4096;
                UpdateSpriteImageMatrix(image);
            }
            JumpObjectMotionToStart(figure);
            SetMotionReverse(figure, firstUsed);
        }
    }
    return scene + CARRIER_LIST;
}
