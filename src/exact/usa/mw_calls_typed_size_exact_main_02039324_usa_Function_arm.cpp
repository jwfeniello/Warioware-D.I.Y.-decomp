/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMessageBarText main_02039324_usa_Function
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define QueueCanvasToVram target_01ff87cc
#define SaveWidgetPositionAndReset target_0200ee98
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
void QueueCanvasToVram(void *, int, int);
void SaveWidgetPositionAndReset(void *);
void UpdateAnimationTimer(void *);
/* (motion, frame, x, ?, y, ?): adds a keyframe; -1 keeps x. */
void StartWidgetMotionDefault(void *, int, int, int, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void FillTilemapSequence(void *, int, int, int, int, int);
}

/* VRAM target of barImages[0]: sub engine, BG, BG2 (canvas.h). */
#define BAR_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define BAR_VRAM 0x200
#define BAR_FIRST_TILE 0x10

/* Shows `text` in the message bar: clears the bar image (colour 1) and
 * resets the pen to (2, 1) with colour 2. A null text keeps the shown one
 * as barPendingMessage (unless one is pending) and clears the bar. If the
 * bar widget rests at MENU_BAR_REST_Y, the text is set at once and the
 * frame redrawn (the alternate frame when the text is barDefaultMessage
 * and barAlternate is set); otherwise the text waits in barPendingMessage
 * while the widget moves back to MENU_BAR_REST_Y over (32 - y) / 4 + 4
 * frames, and the step at the end of the motion (UpdateMessageBar) shows
 * it. The words at 0x23DC-0x23E4 are the pen of DrawNextMessageGlyph. */
extern "C" void ShowMessageBarText(SceneBase *scene, const char *text) {
    u16 frames;
    u16 lastFrame;
    int y;
    int alternate;
    scene->barColor = 2;
    ((const MenuCharCanvasMethods *)scene->barCanvas.methods)->clear(&scene->barCanvas, 1);
    QueueCanvasToVram(&scene->barImages[0], BAR_TARGET, BAR_VRAM);
    if (text == 0) {
        if (scene->barPendingMessage == 0)
            scene->barPendingMessage = scene->barMessage;
        scene->barMessage = text;
        scene->barShownMessage = text;
        return;
    }
    scene->barPenX = 2;
    scene->barPenY = 1;
    SaveWidgetPositionAndReset(&scene->widgets[MENU_BAR_WIDGET]);
    y = MENU_BAR_WIDGET_OF(scene)->y;
    if (y == MENU_BAR_REST_Y) {
        scene->barMessage = text;
        scene->barShownMessage = text;
        UpdateAnimationTimer(scene->widgets[MENU_BAR_WIDGET].motion);
        if (scene->barAlternate && scene->barShownMessage == scene->barDefaultMessage)
            alternate = 1;
        else
            alternate = 0;
        CopyTilemapRectangle(&gSubBg2, 0, BAR_TOP_ROW, 32, 4, scene->barTilemap, 0,
                             alternate << 2);
        FillTilemapSequence(&gSubBg2, 4, BAR_TOP_ROW + 1, (BAR_PALETTE << 12) | BAR_FIRST_TILE,
                            BAR_COLUMNS, BAR_ROWS);
        return;
    }
    frames = (u16)((MENU_BAR_REST_Y - y) / 4);
    scene->barPendingMessage = text;
    lastFrame = (u16)(frames + 4);
    if (frames < 1)
        frames = 1;
    MENU_BAR_WIDGET_OF(scene)->x = 2;
    MENU_BAR_WIDGET_OF(scene)->y = 0;
    MENU_BAR_WIDGET_OF(scene)->motionY = y;
    UpdateAnimationTimer(scene->widgets[MENU_BAR_WIDGET].motion);
    StartWidgetMotionDefault(scene->widgets[MENU_BAR_WIDGET].motion, 0, -1, 0, y, 1);
    StartWidgetMotionDefault(scene->widgets[MENU_BAR_WIDGET].motion, frames, -1, 0,
                             MENU_BAR_REST_Y - 1, 0);
    StartWidgetMotionDefault(scene->widgets[MENU_BAR_WIDGET].motion, lastFrame, -1, 0,
                             MENU_BAR_REST_Y, 0);
}
