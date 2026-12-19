/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearPendingBarText main_020373f0_usa_m2c_sweep_sp2p4_byte
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "wwdiy/menu_ui.h"

void QueueCanvasToVram();

#define CANVAS_VRAM 0x200                  /* byte offset of the bar's tiles in sub BG2 */
#define BAR_BACKGROUND 1

/* Clears the text canvas of the message bar and sends it to VRAM, when a new
 * message is waiting to be shown. */
void ClearPendingBarText(SceneBase *scene) {
    if (scene->barPendingMessage == 0) {
        return;
    }
    ((MenuCharCanvasMethods *)scene->barCanvas.methods)->clear(&scene->barCanvas, BAR_BACKGROUND);
    QueueCanvasToVram(&scene->barImages[0], GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, CANVAS_VRAM);
}
