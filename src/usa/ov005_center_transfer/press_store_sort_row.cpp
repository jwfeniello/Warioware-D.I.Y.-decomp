#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
void HighlightControl(CenterScene *, void *, int pressed, int),
    SetSpriteAnimationIndex(void *, short), MoveSelectionMark(CenterScene *, void *, int);
}

/* A row of the window "Game Sorting" was pressed: selects it and swings the
 * arrow over (two animations in turn). */
extern "C" void PressStoreSortRow(CenterScene *scene, MenuSprite *pressed) {
    CenterStore *store = &gCenterWork->store;
    int row = *(volatile int *)&store->sortChoice;
    for (int i = 0; i < 3; ++i) {
        if (pressed == &scene->sortRows[i]) {
            row = i;
            break;
        }
    }
    if (store->sortChoice == row)
        return;
    store->sortChoice = row;
    HighlightControl(scene, pressed, 1, 1);
    MoveSelectionMark(scene, pressed, 3);
    SetSpriteAnimationIndex(scene->sortArrow.image, scene->sortArrowFlip ? 94 : 93);
    *(int *)((u8 *)&scene->sortArrow + 0xf4) = 1; /* image + 0x2C: runs */
    scene->sortArrowFlip = !scene->sortArrowFlip;
}
