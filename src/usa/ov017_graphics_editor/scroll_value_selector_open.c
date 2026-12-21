typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void SetSpriteAnimationIndex(void *, s16);
void JumpObjectMotionToMiddle(GraphicsWidget *);
void SetMotionReverse(GraphicsWidget *, s32);
void MoveDisplayObjectTo(GraphicsWidgetList *, s32, s32, s32, s32);
void SetHelpText(void *, s32);
void PopulateObjectAnimationSelector(GraphicsObjectMenu *, s32, s32);
void RenderResizedAnimationFrames(GraphicsObjectMenu *, s32, s32, s32);
void DrawAnimationNameLabel(GraphicsObjectMenu *);
void SetFrameEditorPanelCallback(GraphicsObjectMenu *, s32, s32, s32);
void SetUpAnimationPlayer(GraphicsObjectMenu *, s32);
extern u8 gMessageBank[];
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsMenuAnimation; /* animation chosen on the object screen */
extern s32 gGraphicsMenuObject; /* object chosen on the object screen */
s32 GetMessageString(u8 *, s32);
s32 GetObjectSize(u8 *, s32); /* object size 0-3 */

/* Stores `value` and shows it as the animation of the text editor's
 * buttons[1]. */
void SetScrollValueBottom_021fb984(GraphicsTextEditor *editor, s16 value) {
    editor->buttonIcon = value;
    SetSpriteAnimationIndex(editor->buttons[1].image, editor->buttonIcon);
}

/* Opens the animation selector for the chosen object: clears the busy
 * flag, deactivates menuButtons[5], fills the selector with the
 * object's animations, draws their frames at the object's size, shows the
 * object's name, places the frame panel, slides the digits back to (0, 0)
 * and sets help message 0x110000. */
void OpenFrameEditorObjectSelector_021fbbbc(GraphicsObjectMenu *menu) {
    s32 size;

    menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
    SetMotionReverse(&menu->menuButtons[5], 0);
    JumpObjectMotionToMiddle(&menu->menuButtons[5]);
    PopulateObjectAnimationSelector(menu, gGraphicsMenuObject, gGraphicsMenuAnimation);
    size = GetObjectSize(gSaveManagerHigh.game, gGraphicsMenuObject);
    menu->selectorObject = gGraphicsMenuObject;
    RenderResizedAnimationFrames(menu, size, 0, 0);
    SetUpAnimationPlayer(menu, size);
    DrawAnimationNameLabel(menu);
    SetFrameEditorPanelCallback(menu, 0, 1, 1);
    MoveDisplayObjectTo(&menu->digitList, 0, 0, 8, 4);
    SetHelpText(menu->helpText, GetMessageString(gMessageBank, 0x110000));
}

/* OpenFrameEditorObjectSelector_021fbbbc without the busy flag, the object
 * name and the frame panel. */
void OpenObjectAnimationSelector_021fbcb0(GraphicsObjectMenu *menu) {
    s32 size;

    SetMotionReverse(&menu->menuButtons[5], 0);
    JumpObjectMotionToMiddle(&menu->menuButtons[5]);
    PopulateObjectAnimationSelector(menu, gGraphicsMenuObject, gGraphicsMenuAnimation);
    size = GetObjectSize(gSaveManagerHigh.game, gGraphicsMenuObject);
    menu->selectorObject = gGraphicsMenuObject;
    RenderResizedAnimationFrames(menu, size, 0, 0);
    SetUpAnimationPlayer(menu, size);
    MoveDisplayObjectTo(&menu->digitList, 0, 0, 8, 4);
    SetHelpText(menu->helpText, GetMessageString(gMessageBank, 0x110000));
}
