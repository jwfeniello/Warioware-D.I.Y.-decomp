typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/scene.h"
#include "wwdiy/decls/main_graphics.h"

/* Background layer settings; +0xB4 is the main-screen scroll x. */
extern ScreenSettings gScreens[2];
#define MAIN_SCROLL_X (gScreens[SCREEN_MAIN].bgScroll[0][0])
/* The editor's member callbacks (8 bytes each). */
extern EditorCallback gMicrogameEditorCallbacks[];
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 0x70

/* Starts sliding `panel` out to the left: puts it at x = -(main-screen
 * scroll x), at the list scroll (y = -listScrollTarget x 8), and moves it
 * to x = -256 (MoveDisplayObjectTo arguments 7, 2). Its
 * onUpdate becomes callback 263 and its onFinish callback 259. */
void SetupScrolledPanelSlideA(MicrogameEditor *editor, EditorPanel *panel) {
    EditorCallback onUpdate, onFinish;
    s16 x = (s16)-MAIN_SCROLL_X;
    s16 y = (s16)(-editor->listScrollTarget * 8);

    PlaceDisplayObject(panel, x, y);
    MoveDisplayObjectTo(panel, -256, y, 7, 2);
    onUpdate.words[0] = gMicrogameEditorCallbacks[263].words[0];
    onUpdate.words[1] = gMicrogameEditorCallbacks[263].words[1] - THIS_ADJUSTMENT;
    panel->onUpdate = onUpdate;
    onFinish.words[0] = gMicrogameEditorCallbacks[259].words[0];
    onFinish.words[1] = gMicrogameEditorCallbacks[259].words[1] - THIS_ADJUSTMENT;
    panel->onFinish = onFinish;
}
