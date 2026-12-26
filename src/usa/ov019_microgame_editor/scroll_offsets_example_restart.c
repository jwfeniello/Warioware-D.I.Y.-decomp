typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_play.h"  /* gScreens (data_020c94f4) */

void target_021f9724();  /* StartEditorExample (proposed) */

/* Scrolls both sub-screen layers so that `anchor` sits at the origin. */
void ScrollSubLayersToControl(MicrogameEditor *editor, EditorControl *anchor) {
    gScreens[SCREEN_SUB].bgScroll[0][0] = (s32) (0 - (anchor->x + anchor->originX));
    gScreens[SCREEN_SUB].bgScroll[0][1] = (s32) (0 - (anchor->y + anchor->originY));
    gScreens[SCREEN_SUB].bgScroll[3][0] = (s32) (0 - (anchor->x + anchor->originX));
    gScreens[SCREEN_SUB].bgScroll[3][1] = (s32) (0 - (anchor->y + anchor->originY));
}

/* As ScrollSubLayersToControl, with the second layer 24 pixels
 * higher. */
void ScrollSubLayersToRaisedControl(MicrogameEditor *editor, EditorControl *anchor) {
    gScreens[SCREEN_SUB].bgScroll[0][0] = (s32) (0 - (anchor->x + anchor->originX));
    gScreens[SCREEN_SUB].bgScroll[0][1] = (s32) (0 - (anchor->y + anchor->originY));
    gScreens[SCREEN_SUB].bgScroll[3][0] = (s32) (0 - (anchor->x + anchor->originX));
    gScreens[SCREEN_SUB].bgScroll[3][1] = (s32) (-0x18 - (anchor->y + anchor->originY));
}

/* A control callback (data_0220bb98): calls target_021f9724 once the time of
 * the panel `source` reaches 0x14000 (20 ticks). */
void RestartEditorExampleLater(MicrogameEditor *editor, EditorPanel *source) {
    if (source->time < 0x14000) {
        return;
    }
    target_021f9724(editor);
}
