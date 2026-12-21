typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
u32 JumpObjectMotionToEnd(GraphicsWidgetList *);
void PlayMotionWithCallback(GraphicsWidgetList *, s32, GraphicsCallback);
void PlaceDisplayObject(GraphicsWidgetList *, s32, s32);
void MoveDisplayObjectTo(GraphicsWidgetList *, s32, s32, u32, u8);

/* When `place` is set, puts sourceNameList at (0, 0), slides it to x 0x48 and
 * finishes the slide at once; then clears its end callback, passing
 * `mode` to PlayMotionWithCallback. */
void SetFrameEditorAnimation(GraphicsObjectMenu *menu, s32 place, s32 mode) {
    if (place != 0) {
        PlaceDisplayObject(&menu->sourceNameList, 0, 0);
        MoveDisplayObjectTo(&menu->sourceNameList, 0x48, 0, 8U, 4);
        JumpObjectMotionToEnd(&menu->sourceNameList);
    }
    PlayMotionWithCallback(&menu->sourceNameList, mode, gNoCallback);
}
