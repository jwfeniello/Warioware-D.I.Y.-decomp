/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMakerGameLength ov012_021e4238_usa_point_update
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_maker.h"

extern M2C_UNK gMakerCallbacks;
void PlaySoundEffect(void *, s32);
void SetControlVisibility(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);

/* Callback table entry 54 (byte offset 0x1B0): the length picker's step,
 * AnimateCreationModePanelTilemap (probably). */
#define CALLBACK_ENTRY (54 * 8)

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
        MoveSpriteToObjectPos(&scene->lengthWidgets[LENGTH_CURSOR], &scene->lengthWidgets[choice], 8U, 4);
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
        scene->lengthPicker.timer = 0;
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&gMakerCallbacks, s32 *, CALLBACK_ENTRY);
            point.y = M2C_FIELD(&gMakerCallbacks, s32 *, CALLBACK_ENTRY + 4) - SCENE_CALLBACK_ADJUST;
            *(struct Point *)&scene->lengthPicker.step = point;
        }
    }
}
