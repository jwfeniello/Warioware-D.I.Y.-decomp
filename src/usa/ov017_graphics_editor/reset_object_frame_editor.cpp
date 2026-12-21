typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" u32 JumpObjectMotionToEnd(void *);
extern "C" void OpenObjectFrameEditor(GraphicsObjectMenu *);

/* Fade callback (table entry 66) set by the cancel button of the copy
 * screens (EditorShowControlButtonHandler_021f9fa8): clears the busy flag and the fade callback, reopens
 * the object screen and finishes the animations of the tile counter, the
 * animation list and the ten menu buttons at once. The callback is
 * cleared with a null C++ pointer to member. */
extern "C" void ResetObjectFrameEditor(GraphicsObjectMenu *menu) {
    s32 i;

    menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
    *(Callback *)&menu->fadeCallback = 0;
    OpenObjectFrameEditor(menu);
    JumpObjectMotionToEnd(&menu->digitList);
    JumpObjectMotionToEnd(&menu->animationList);
    i = 0;
    do {
        JumpObjectMotionToEnd(&menu->menuButtons[i]);
        i += 1;
    } while (i < 10);
}
