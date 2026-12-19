/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HoldLengthPickerFrame ov012_021e30ac_usa_point_update
#define CopyTilemap target_02008fe0
#define StartMotionDelay target_0200f274
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
#include "wwdiy/microgame_maker.h"


extern SceneCallback gMakerCallbacks[];
/* Entry 65 of gMakerCallbacks, StartLengthPreview. */
#define MAKER_CB_START_PREVIEW 65
void CopyTilemap(void *, s32, s32, void *);
void StartMotionDelay(void *, u16);


/* Copies tilemap276C to sub BG0 and runs the length picker's animation
 * for 30 frames, with callback 65 at its end. */
void HoldLengthPickerFrame(MicrogameMaker *scene) {
    CopyTilemap(&gSubBg0, 4, 4, &scene->tilemap276C);
    StartMotionDelay(&scene->lengthPicker, 0x1EU);
    {
        SceneCallback step = gMakerCallbacks[MAKER_CB_START_PREVIEW];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->lengthPicker.done = step;
    }
}
