typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
void PlayMotionWithCallback(GraphicsWidgetList *, s32, GraphicsCallback);
void DrawAnimationNameLabel(GraphicsObjectMenu *);

/* Draws the object name and clears the end callback of the frame panel
 * (argument 1 as in SetFrameEditorAnimation). */
void ResetGraphicsAnimCallback(GraphicsObjectMenu *menu) {
    DrawAnimationNameLabel(menu);
    PlayMotionWithCallback(&menu->framePanel, 1, gNoCallback);
}
