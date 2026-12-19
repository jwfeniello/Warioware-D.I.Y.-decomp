/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMakerGameLength ov012_021e4238_usa_point_update
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define MoveDisplayObjectToObject target_0200f144
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gMakerCallbacks[];
void PlaySoundEffect(void *, s32);
void SetControlVisibility(void *, s32);
void MoveDisplayObjectToObject(void *, void *, u16, s32);


/* Length option press handler: when another length is chosen, plays the
 * select sound, makes the option's id the length choice, moves the cursor
 * to it, shows the matching preview and restarts the length picker's step. */
void SelectMakerGameLength(MicrogameMaker *scene, MakerWidget *option) {
    u8 choice;
    s32 isShort;
    s32 isLong;

    if (scene->lengthChoice != option->id) {
        PlaySoundEffect(scene->sound, MAKER_SOUND_SELECT);
        choice = option->id;
        scene->lengthChoice = (u32) choice;
        MoveDisplayObjectToObject(&scene->lengthWidgets[LENGTH_CURSOR], &scene->lengthWidgets[choice], 8U, 4);
        isShort = scene->lengthChoice == MAKER_LENGTH_SHORT;
        SetControlVisibility(&scene->shortPreviewList, isShort);
        isLong = scene->lengthChoice == MAKER_LENGTH_LONG;
        SetControlVisibility(&scene->longPreviewList, isLong);
        scene->lengthPicker.timer = 0;
        {
            SceneCallback step = gMakerCallbacks[MAKER_CB_LENGTH_BLINK];
            step.adjust -= SCENE_CALLBACK_ADJUST;
            scene->lengthPicker.step = step;
        }
    }
}
