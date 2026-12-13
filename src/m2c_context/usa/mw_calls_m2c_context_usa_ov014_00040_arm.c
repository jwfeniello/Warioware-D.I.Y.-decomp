/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK gSaveManagerHigh;
extern s32 gEditLock;

/* Whether `panel` of the shown comic can't be edited (proposed
 * IsComicPanelLocked): never while nothing is locked, always while
 * read-only, otherwise when the panel's panelLocked byte is set. */
s32 ov014_021e25fc_usa_context(ComicHome *home, s32 panel) {
    if (gEditLock == COMIC_EDIT_FREE) {
        return 0;
    }
    if (gEditLock == COMIC_EDIT_READ_ONLY) {
        return 1;
    }
    if ((*(ComicData **)((u8 *)&gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD))->panelLocked[panel] != 0) {
        return 1;
    }
    return 0;
}
