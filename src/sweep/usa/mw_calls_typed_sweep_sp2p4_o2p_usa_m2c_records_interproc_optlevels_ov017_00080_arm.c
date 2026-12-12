/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFramePickerObject ov017_021ec058_usa_m2c_records_interproc_sweep_sp2p4_natural_o2p
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define GetObjectArtFrameCount target_02031458
#define PlaySoundEffect target_02005ba4
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define RefreshGraphicsFramePreviews target_021f489c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
s32 GetObjectArtFrameCount(u8 *game, s32 object, s32 animation);
void PlaySoundEffect(void *, s32);
void SetAnimationActive(GraphicsWidget *, s32);
void MoveSpriteToObjectPos(GraphicsWidget *, GraphicsWidget *, u16, s32);
void RefreshGraphicsFramePreviews(GraphicsEditor *, s32);

/* Frame picker, animation button pressed: picks animation id - 0x14 when it
 * has frames and is not picked already, moves the picker cursor onto the
 * button, clears the active bit of the two name widgets, redraws the frame
 * previews and plays sound effect 0xE. */
void SelectFramePickerObject(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 animation;
    s32 i;

    animation = button->id - 0x14;
    if ((GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, animation) != 0) && (editor->pickerAnimation != animation)) {
        editor->pickerAnimation = animation;
        MoveSpriteToObjectPos(&editor->pickerWidgets[PICKER_CURSOR], button, 8U, 4);
        i = 0; /* do-while as in the retail code */
        do {
            SetAnimationActive(&editor->pickerWidgets[PICKER_NAME_WIDGETS + i], 0);
            i += 1;
        } while (i < 2);
        RefreshGraphicsFramePreviews(editor, 0);
        PlaySoundEffect(&editor->soundEffects, 0xE);
    }
}
