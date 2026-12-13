/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectStudioOption ov003_021df18c_usa_arithmetic
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ShowStudioOptionMessage target_021df3c0
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;

void PlaySoundEffect(void *sound, int effect);
void MoveWidgetToAbsolutePositionAlt(SceneSprite *sprite, int x, int y, int a, int b);
void SetEntryAnimation(SceneSprite *sprite, int a, int b);
extern s32 gStudioSelection;
void ShowStudioOptionMessage(DiyStudio *studio);

/* A touched object (STUDIO_CALLBACK_SELECT): unless it is already
 * selected, selects its option (the button's id), plays sound 14, moves
 * the cursor to the button, highlights the option and shows its message. */
void SelectStudioOption(DiyStudio *studio, SceneSprite *button) {
    s32 next;
    s32 option;
    u8 id;

    id = button->id;
    if (gStudioSelection == id) {
        return;
    }
    gStudioSelection = (s32) id;
    PlaySoundEffect(studio->base.sounds[0], 0xE);
    MoveWidgetToAbsolutePositionAlt(&studio->buttons[STUDIO_BUTTON_CURSOR], button->x, button->y, 8, 4);
    SetEntryAnimation(&studio->buttons[STUDIO_BUTTON_CURSOR], gStudioSelection, 0);
    option = 0;
    do {
        /* The index is computed before the test, as in the retail code. */
        next = option + STUDIO_BUTTON_HIGHLIGHT;
        if (option == gStudioSelection) {
            SetEntryAnimation((SceneSprite *) ((next * 0x170) + (u8 *) studio->buttons), 0, 1);
        } else {
            SetEntryAnimation((SceneSprite *) ((next * 0x170) + (u8 *) studio->buttons), 0, 0);
        }
        option += 1;
    } while (option < STUDIO_OPTIONS);
    ShowStudioOptionMessage(studio);
}
