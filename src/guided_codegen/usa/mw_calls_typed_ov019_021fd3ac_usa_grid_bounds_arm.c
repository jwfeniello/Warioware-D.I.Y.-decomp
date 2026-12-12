/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SnapEditorRegionToGrid ov019_021fd3ac_usa_grid_bounds
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* Rounds the motion-preview area (areaLeft, areaTop, areaRight,
 * areaBottom) to the 8-pixel grid, separately for x and y. The smaller
 * edge is rounded to the nearest multiple of 8. The larger one is rounded
 * to a multiple of 8 (up from 3 past one) and then made 1 less, unless
 * both edges landed on the same multiple. Equal edges are both rounded to
 * the nearest multiple. */
void SnapEditorRegionToGrid(MicrogameEditor *editor) {
    s16 top;
    s16 left;
    s16 snappedLeft;
    s16 snappedTop;
    s16 bottom;
    s16 right;

    right = editor->areaRight;
    left = editor->areaLeft;
    if ((s32) left < (s32) right) {
        editor->areaLeft = (left + 4) & ~7;
        editor->areaRight = (editor->areaRight + 5) & ~7;
        if (editor->areaLeft != editor->areaRight) {
            editor->areaRight--;
        }
    } else if ((s32) left > (s32) right) {
        editor->areaLeft = (left + 5) & ~7;
        editor->areaRight = (editor->areaRight + 4) & ~7;
        snappedLeft = editor->areaLeft;
        if (snappedLeft != editor->areaRight) {
            editor->areaLeft = snappedLeft - 1;
        }
    } else {
        editor->areaLeft = (left + 4) & ~7;
        editor->areaRight = (editor->areaRight + 4) & ~7;
    }
    bottom = editor->areaBottom;
    top = editor->areaTop;
    if ((s32) top < (s32) bottom) {
        editor->areaTop = (top + 4) & ~7;
        editor->areaBottom = (editor->areaBottom + 5) & ~7;
        if (editor->areaTop != editor->areaBottom) {
            editor->areaBottom--;
        }
        return;
    }
    if ((s32) top > (s32) bottom) {
        editor->areaTop = (top + 5) & ~7;
        editor->areaBottom = (editor->areaBottom + 4) & ~7;
        snappedTop = editor->areaTop;
        if (snappedTop != editor->areaBottom) {
            editor->areaTop = snappedTop - 1;
        }
        return;
    }
    editor->areaTop = (top + 4) & ~7;
    editor->areaBottom = (editor->areaBottom + 4) & ~7;
}
