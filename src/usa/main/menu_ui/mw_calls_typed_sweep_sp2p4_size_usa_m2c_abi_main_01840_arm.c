/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGameCase main_02040f98_usa_m2c_abi_sweep_sp2p4_byte_s
#define ShowCaseLengthDigits main_02042388_usa_m2c_abi_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define DrawCaseCommonParts target_02040e78
#define FillCanvasRange target_01ff83b0
#define QueueCanvasToVram target_01ff87cc
#define DrawAlignedSpriteLabel target_02041598
#define SetCaseKind target_020422a8
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

int FillCanvasRange();
int QueueCanvasToVram();
int SetControlVisibility();
extern int DrawCaseCommonParts();
void DrawAlignedSpriteLabel();
void SetCaseKind();

/* Draws a game's package on the case: switches the case to the game layout
 * if needed, draws what all kinds have (DrawCaseCommonParts) and the
 * maker's name. With `unknown1C5` set the package is drawn with other
 * tilemap rows and image110 is cleared and shown on it. */
void DrawGameCase(CreationCase *box, CreationHeader *header, int chart, unsigned char unknown1C5) {
    MenuSprite *sprite228;

    if (header != 0) {
        box->unknown1C5 = unknown1C5;
        if (box->kind != SAVE_KIND_GAME) {
            SetCaseKind(box, SAVE_KIND_GAME);
        }
        DrawCaseCommonParts(box, header, chart);
        if (box->caseAuthor != 0) {
            header->author[sizeof(header->author) - 1] = 0;
            DrawAlignedSpriteLabel(box, box->caseAuthor, header->author, 8, 2, 1, 0U, 0U, 0U, 0U);
        }
        sprite228 = box->sprite228;
        if (sprite228 != 0) {
            SetControlVisibility(sprite228, 0);
        }
        if (box->unknown1C5 != 0) {
            FillCanvasRange(&box->image110, 0, 1, box->image110.size);
            QueueCanvasToVram(&box->image110, box->layer, 0x5400);
        }
    }
}

/* Shows the three digits of a record's length on a record's case only. */
void ShowCaseLengthDigits(CreationCase *box, int kind) {
    MenuSprite *digit;
    int visible;
    int i;

    if (kind == SAVE_KIND_RECORD) {
        visible = 1;
    } else {
        visible = 0;
    }
    i = 0;
    do {
        digit = box->lengthDigits[i];
        if (digit != 0) {
            SetControlVisibility(digit, visible);
        }
        i += 1;
    } while (i < 3);
}
