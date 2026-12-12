/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMessageBar main_02037438_usa_layout
#define CopyTilemapRectangle target_0200906c
#define SetTilemapRectPalette target_02009578
#define FillTilemapSequence target_02009770
#define SetWidgetValueAndAnimate target_02039324
/* NAMES END */
#include "wwdiy/scene.h"

/* (map, x, y, width, height, source, source x, source y): copies a
 * rectangle of cells. */
void CopyTilemapRectangle(BgLayer *, int, int, unsigned, unsigned, void *, int, int);
/* (map, x, y, width, height, palette): sets the palette of a rectangle of
 * cells. */
void SetTilemapRectPalette(BgLayer *, unsigned, unsigned, int, int, int);
/* (map, x, y, first cell, width, height): fills a rectangle with cell
 * values counting up from `first`. */
void FillTilemapSequence(BgLayer *, unsigned, int, unsigned short, unsigned, unsigned);
/* Shows a message in the bar: animates the change, or sets it at once. */
void SetWidgetValueAndAnimate(SceneBase *, int);

#define BAR_TEXT_CELLS 0xD010      /* BAR_PALETTE, from character 0x10 */

/* SCENE_STEP_UPDATE_BAR: shows barPendingMessage if one is waiting, then
 * redraws the message bar on sub BG2: the frame (the alternate one while
 * barAlternate is set and the default message is shown), the text cells,
 * and palette 13 over the bar. */
void UpdateMessageBar(SceneBase *scene) {
    int pending;
    int alternate;

    pending = scene->barPendingMessage;
    if (pending != 0) {
        SetWidgetValueAndAnimate(scene, pending);
        scene->barPendingMessage = 0;
    }
    if ((scene->barAlternate != 0) && (scene->barShownMessage == scene->barDefaultMessage)) {
        alternate = 1;
    } else {
        alternate = 0;
    }
    CopyTilemapRectangle(&gSubBg2, 0, BAR_TOP_ROW, 32, 4, scene->barTilemap, 0,
                         alternate * BAR_ALTERNATE_ROWS);
    FillTilemapSequence(&gSubBg2, 4, BAR_TOP_ROW + 1, BAR_TEXT_CELLS, BAR_COLUMNS, BAR_ROWS);
    SetTilemapRectPalette(&gSubBg2, 3, BAR_TOP_ROW, 29, 4, BAR_PALETTE);
}
