typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
void OpenAnimationSourceSelector(GraphicsObjectMenu *);

/* Callback: clears the fade callback, opens the animation
 * source selector and finishes the animation of menuButtons[8] (cancel). */
void OpenAnimationSourceSelectorAndRefresh(GraphicsObjectMenu *menu) {
    menu->fadeCallback = gNoCallback;
    OpenAnimationSourceSelector(menu);
    JumpObjectMotionToEnd(&menu->menuButtons[8]);
}
