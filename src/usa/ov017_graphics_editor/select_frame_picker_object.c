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
void SetMotionReverse(GraphicsWidget *, s32);
void MoveDisplayObjectToObject(GraphicsWidget *, GraphicsWidget *, u16, s32);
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
        MoveDisplayObjectToObject(&editor->pickerWidgets[PICKER_CURSOR], button, 8U, 4);
        i = 0; /* do-while as in the retail code */
        do {
            SetMotionReverse(&editor->pickerWidgets[PICKER_NAME_WIDGETS + i], 0);
            i += 1;
        } while (i < 2);
        RefreshGraphicsFramePreviews(editor, 0);
        PlaySoundEffect(&editor->soundEffects, 0xE);
    }
}
