/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutMakerInfoTab ov012_021e9324_usa_pair_copies
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define SetEntryAnimation target_02011960
#define StartLengthPreview target_021e2da4
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gNoCallback;
extern s32 gMakerInfoItem;
void SetControlVisibility(void *control, s32 visible);
void MoveControlToControl(void *control, void *target);
void MoveSpriteToObjectPos(void *sprite, void *target, s32, s32);
void SetEntryAnimation(void *control, s32 animation, s32 frame);
void StartLengthPreview(MicrogameMaker *scene);

/* Places the info tab's cursor on the item chosen (at once, or moving
 * there), shows the game's length on the length item, and on the info
 * tab's length item shows the short or long preview and starts its
 * animation (StartLengthPreview); otherwise stops the length
 * picker's callbacks and hides both previews. */
void LayoutMakerInfoTab(MicrogameMaker *scene, s32 immediately) {
    s32 isShort;
    s32 isLong;
    s32 lengthShown;

    if (immediately != 0) {
        MoveControlToControl(&scene->infoWidgets[INFO_CURSOR], &scene->infoWidgets[gMakerInfoItem]);
    } else {
        MoveSpriteToObjectPos(&scene->infoWidgets[INFO_CURSOR], &scene->infoWidgets[gMakerInfoItem], 8, 4);
    }
    SetEntryAnimation(&scene->infoWidgets[INFO_CURSOR], gMakerInfoItem, 0);
    SetEntryAnimation(&scene->infoWidgets[INFO_LENGTH], 0, scene->lengthChoice);
    if ((scene->tabGroup.selected == MAKER_TAB_INFO) && (gMakerInfoItem == MAKER_INFO_LENGTH)) {
        lengthShown = 1;
    } else {
        lengthShown = 0;
    }
    if (lengthShown != 0) {
        if (scene->lengthChoice == MAKER_LENGTH_SHORT) {
            isShort = 1;
        } else {
            isShort = 0;
        }
        SetControlVisibility(&scene->shortPreviewList, isShort);
        if (scene->lengthChoice == MAKER_LENGTH_LONG) {
            isLong = 1;
        } else {
            isLong = 0;
        }
        SetControlVisibility(&scene->longPreviewList, isLong);
        /* Always false here; without the test the code differs. */
        if (lengthShown == 0) {
            return;
        }
        StartLengthPreview(scene);
        return;
    }
    scene->lengthPicker.done = gNoCallback;
    scene->lengthPicker.step = gNoCallback;
    SetControlVisibility(&scene->shortPreviewList, 0);
    SetControlVisibility(&scene->longPreviewList, 0);
}
