typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

 SetControlVisibility();
 SetMotionReverse();
 MoveDisplayObjectToObject();
 DrawCreationModeBackgrounds();
 LayoutMakerAnimationPreviews();
extern s32 gMakerObject;
extern s32 gMakerArtItem;

/* Ends the choice of a copy target: unlocks and recolours the object
 * buttons, returns to the art item the copy started from
 * (copySourceItem) and puts the cursor back on it, then shows the art
 * panel again instead of the copy panel. */
void CancelObjectCopy(MicrogameMaker *scene) {
    MakerWidget *button;
    MakerWidget *buttons;
    s32 item;

    SetControlVisibility(&scene->artButtons[ART_BUTTON_BACKGROUND], 1);
    SetControlVisibility(&scene->artButtons[33], 1);
    buttons = scene->artButtons;
    item = 0;
    do {
        item += 1;
        button = &buttons[item];
        button->attributes = (u16) (button->attributes & ~MAKER_PALETTE_MASK);
        button->flags = (u8) (button->flags & ~MAKER_LOCKED);
    } while (item < MAKER_OBJECTS);
    gMakerArtItem = scene->copySourceItem;
    scene->copySourceItem = MAKER_NO_ITEM;
    gMakerObject = gMakerArtItem - 1;
    scene->base.control.flags = (u8) (scene->base.control.flags & ~MAKER_LOCKED);
    MoveDisplayObjectToObject(&scene->artButtons[ART_BUTTON_CURSOR], &buttons[gMakerArtItem], 8, 4);
    LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
    SetMotionReverse(&scene->objectNameList, 0);
    SetMotionReverse(&scene->costList, 0);
    scene->tabGroup.flags = (u8) (scene->tabGroup.flags & ~MAKER_LOCKED);
    SetControlVisibility(&scene->objectPanel, 1);
    SetControlVisibility(&scene->copyPanel, 0);
    DrawCreationModeBackgrounds(scene);
}
