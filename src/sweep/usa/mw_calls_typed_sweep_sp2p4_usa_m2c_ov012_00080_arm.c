/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStackEntryFromTop ov012_021e66a8_usa_m2c_sweep_sp2p4_natural
#define LoadCreationObjectPreview ov012_021e7150_usa_m2c_sweep_sp2p4_natural
#define SetMakerItemIcon ov012_021e7c18_usa_m2c_sweep_sp2p4_byte
#define ShowMakerItemIcon ov012_021e7c48_usa_m2c_sweep_sp2p4_byte
#define ShowCreationModeEntryControl ov012_021e8370_usa_m2c_sweep_sp2p4_natural
#define RefreshCreationPreviewWidgets ov012_021e8574_usa_m2c_sweep_sp2p4_byte
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadObjectPreviewFrames target_021e7208
#define gSaveManagerHigh target_021cad24
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define InitPreviewDescriptor target_02016854
#define ShowArtCapacityDigits target_021e87d4
#define HasBackgroundPixels target_02030914
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_maker.h"

 SetSpriteAnimationIndex();
 SetControlVisibility();
 SetAnimationActive();
 SetControlPositionAndRefresh();
 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 InitPreviewDescriptor();
 GetSpriteTileOffsetForEngine();
 LoadObjectPreviewFrames();
 ShowArtCapacityDigits();
extern M2C_UNK gSaveManagerHigh;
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
    index = (M2C_FIELD(manager, s32 *, MANAGER_STACK_COUNT) - 1) - depth;
    if (index >= 0) {
        return M2C_FIELD(((u8 *)manager + (index * 4)), s32 *, MANAGER_STACK);
    }
    return -1;
}

/* Points the preview layer at the picture for the tab shown: on the art
 * tab the background picture (when the background has pixels) or the
 * object's frames (LoadObjectPreviewFrames), on the assembly tab the
 * scene picture. */
void LoadCreationObjectPreview(MicrogameMaker *scene) {
    s16 tab;

    InitPreviewDescriptor(&scene->previewLayer, &scene->backgroundPicture, 0x27, 2);
    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
            if (HasBackgroundPixels(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET)) == 0) {
                return;
            }
            scene->previewLayer.surface = &scene->backgroundPicture;
            GetSpriteTileOffsetForEngine(&scene->previewLayer);
            return;
        }
        LoadObjectPreviewFrames(scene);
        return;
    case MAKER_TAB_ASSEMBLY:
        scene->previewLayer.surface = &scene->scenePicture;
        GetSpriteTileOffsetForEngine(&scene->previewLayer);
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
    SetAnimationActive(&scene->icon, 0);
}

/* Shows the item icon's sprite and restarts its animation. */
void ShowMakerItemIcon(MicrogameMaker *scene) {
    SetSpriteAnimationIndex(scene->icon.image, (s16) (gMakerItemIcon + MAKER_ICON_ANIMATION));
    scene->icon.flags2C = (u8) ((scene->icon.flags2C & ~MAKER_ACTIVE) | MAKER_ACTIVE);
}

/* Moves the art cursor (and, outside a copy, the item marker) to the art
 * item's button, at once or over 8 frames. The cursor's animation and the
 * marker depend on whether an object or the background is chosen. */
void ShowCreationModeEntryControl(MicrogameMaker *scene, s32 immediate) {
    M2C_UNK isObject;
    s16 x;
    s16 y;
    MakerWidget *button;
    s32 markerShown;

    if (gMakerArtItem != MAKER_ART_BACKGROUND) {
        isObject = 1;
    } else {
        isObject = 0;
    }
    SetEntryAnimation(&scene->artButtons[ART_BUTTON_CURSOR], isObject, 0);
    button = &scene->artButtons[gMakerArtItem];
    x = button->x;
    y = button->y;
    if (gMakerArtItem != MAKER_ART_BACKGROUND) {
        markerShown = 1;
    } else {
        markerShown = 0;
    }
    SetControlVisibility(&scene->artButtons[ART_BUTTON_COPY_SOURCE], markerShown);
    if (immediate != 0) {
        SetControlPositionAndRefresh(&scene->artButtons[ART_BUTTON_CURSOR], x, y);
        SetControlPositionAndRefresh(&scene->artButtons[ART_BUTTON_COPY_SOURCE], x, y);
        return;
    }
    MoveWidgetToAbsolutePositionAlt(&scene->artButtons[ART_BUTTON_CURSOR], x, y, 8, 4);
    if (scene->copySourceItem != MAKER_NO_ITEM) {
        return;
    }
    MoveWidgetToAbsolutePositionAlt(&scene->artButtons[ART_BUTTON_COPY_SOURCE], x, y, 8, 4);
}

/* Stops the object name and costList animations, shows the capacity list
 * only for an object and shows the game's free art capacity. */
void RefreshCreationPreviewWidgets(MicrogameMaker *scene) {
    s32 isObject;

    SetAnimationActive(&scene->objectNameList, 0);
    SetAnimationActive(&scene->costList, 0);
    if (gMakerArtItem != MAKER_ART_BACKGROUND) {
        isObject = 1;
    } else {
        isObject = 0;
    }
    /* capacityList.flags2C, addressed as a byte of the scene: through the
     * struct field the compiler drops the "& 1". */
    M2C_FIELD(scene, u8 *, 0xD720) = (u8) ((M2C_FIELD(scene, u8 *, 0xD720) & ~MAKER_ACTIVE) | (isObject & 1));
    ShowArtCapacityDigits(scene, GetFreeObjectTileCount(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET)));
}
