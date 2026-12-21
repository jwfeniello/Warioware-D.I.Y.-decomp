typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void JumpObjectMotionToEnd();
void PlayMotionWithCallback();
void PlaceDisplayObject();
void MoveDisplayObjectTo();
extern GraphicsCallback gNoCallback; /* the empty callback */

/* When place is set, puts the frame panel at (0x48, y) at once (positions
 * it at x 0, starts the move and finishes it); then calls
 * PlayMotionWithCallback on the panel with value and the empty callback. */
void SetFrameEditorPanelCallback(GraphicsObjectMenu *menu, s32 y, s32 place, s32 value) {
    if (place != 0) {
        PlaceDisplayObject(&menu->framePanel, 0, y);
        MoveDisplayObjectTo(&menu->framePanel, 0x48, y, 8, 4);
        JumpObjectMotionToEnd(&menu->framePanel);
    }
    PlayMotionWithCallback(&menu->framePanel, value, gNoCallback);
}
