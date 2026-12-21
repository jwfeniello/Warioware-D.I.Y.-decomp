typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"

s32 SetSpriteAnimationIndex();
s32 SetControlVisibility();
s32 SetMotionReverse();
s32 PlaceDisplayObject();
s32 MoveDisplayObjectTo();
s32 SetEntryAnimation();
s32 SetTileLayer();
s32 QueueTileLayerUpload();
s32 LoadObjectPreviewFrames();
s32 ShowArtCapacityDigits();
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gMakerArtItem;
extern s32 gMakerItemIcon;
s32 HasBackgroundPixels();
u32 GetFreeObjectTileCount();

/* The scene manager keeps a stack of scene modes: the count at +0x6C and
 * the modes from +0x4C. */
#define MANAGER_STACK 0x4C
#define MANAGER_STACK_COUNT 0x6C

/* Returns the scene mode `depth` entries below the top of the manager's
 * stack (0 the top), or -1 past the bottom. */
s32 GetStackEntryFromTop(MicrogameMaker *scene, s32 depth) {
    s32 index;
    void *manager;

    manager = scene->base.manager;
    index = (*(s32 *)((u8 *)manager + MANAGER_STACK_COUNT) - 1) - depth;
    if (index >= 0) {
        return *(s32 *)((u8 *)manager + index * 4 + MANAGER_STACK);
    }
    return -1;
}

/* Points the preview layer at the picture for the tab shown: on the art
 * tab the background picture (when the background has pixels) or the
 * object's frames (LoadObjectPreviewFrames), on the assembly tab the
 * scene picture. */
void ShowMakerTabPreview(MicrogameMaker *scene) {
    s16 tab;

    SetTileLayer(&scene->previewLayer, &scene->backgroundPicture, 0x27, 2);
    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
            if (HasBackgroundPixels(gSaveManagerHigh.writeRecord) == 0) {
                return;
            }
            scene->previewLayer.surface = &scene->backgroundPicture;
            QueueTileLayerUpload(&scene->previewLayer);
            return;
        }
        LoadObjectPreviewFrames(scene);
        return;
    case MAKER_TAB_ASSEMBLY:
        scene->previewLayer.surface = &scene->scenePicture;
        QueueTileLayerUpload(&scene->previewLayer);
        return;
    }
}

/* Makes `icon` the item icon (gMakerItemIcon); when it changes, stops the
 * icon's animation (ShowMakerItemIcon shows the new one). */
void SetMakerItemIcon(MicrogameMaker *scene, s32 icon) {
    if (gMakerItemIcon == icon) {
        return;
    }
    gMakerItemIcon = icon;
    SetMotionReverse(&scene->icon, 0);
}

/* Shows the item icon's sprite and restarts its animation. */
void ShowMakerItemIcon(MicrogameMaker *scene) {
    SetSpriteAnimationIndex(scene->icon.image, (s16) (gMakerItemIcon + MAKER_ICON_ANIMATION));
    scene->icon.flags2C = ((scene->icon.flags2C & ~MAKER_ACTIVE) | MAKER_ACTIVE);
}

/* Moves the art cursor (and, outside a copy, the item marker) to the art
 * item's button, at once or over 8 frames. The cursor's animation and the
 * marker depend on whether an object or the background is chosen. */
void MoveMakerArtCursor(MicrogameMaker *scene, s32 immediate) {
    s32 isObject;
    s16 x;
    s16 y;
    MakerWidget *button;
    s32 markerShown;

    isObject = gMakerArtItem != MAKER_ART_BACKGROUND;
    SetEntryAnimation(&scene->artButtons[ART_BUTTON_CURSOR], isObject, 0);
    button = &scene->artButtons[gMakerArtItem];
    x = button->x;
    y = button->y;
    markerShown = gMakerArtItem != MAKER_ART_BACKGROUND;
    SetControlVisibility(&scene->artButtons[ART_BUTTON_COPY_SOURCE], markerShown);
    if (immediate != 0) {
        PlaceDisplayObject(&scene->artButtons[ART_BUTTON_CURSOR], x, y);
        PlaceDisplayObject(&scene->artButtons[ART_BUTTON_COPY_SOURCE], x, y);
        return;
    }
    MoveDisplayObjectTo(&scene->artButtons[ART_BUTTON_CURSOR], x, y, 8, 4);
    if (scene->copySourceItem != MAKER_NO_ITEM) {
        return;
    }
    MoveDisplayObjectTo(&scene->artButtons[ART_BUTTON_COPY_SOURCE], x, y, 8, 4);
}

/* Stops the object name and costList animations, shows the capacity list
 * only for an object and shows the game's free art capacity. */
void RefreshCreationPreviewWidgets(MicrogameMaker *scene) {
    s32 isObject;

    SetMotionReverse(&scene->objectNameList, 0);
    SetMotionReverse(&scene->costList, 0);
    if (gMakerArtItem != MAKER_ART_BACKGROUND) {
        isObject = 1;
    } else {
        isObject = 0;
    }
    /* capacityList.flags2C, addressed as a byte of the scene: through the
     * struct field the compiler drops the "& 1". */
    ((u8 *)scene)[0xD720] = (u8) ((((u8 *)scene)[0xD720] & ~MAKER_ACTIVE) | (isObject & 1));
    ShowArtCapacityDigits(scene, GetFreeObjectTileCount(gSaveManagerHigh.writeRecord));
}
