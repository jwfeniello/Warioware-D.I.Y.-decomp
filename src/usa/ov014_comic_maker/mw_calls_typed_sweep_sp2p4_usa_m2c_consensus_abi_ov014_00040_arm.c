/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsComicPanelDrawn target_02032224
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
#define NULL 0

s32 IsComicPanelDrawn(ComicData *comic, s32 panel);

/* Whether `panel` of `comic` is used (proposed IsComicPanelUsed): the comic
 * exists and the panel has a pixel drawn or was started (panelStarted).
 * The scene is not used. */
s32 ov014_021e2330_usa_m2c_consensus_abi_sweep_sp2p4_byte(ComicHome *home, ComicData *comic, s32 panel) {
    if (comic == NULL) {
        return 0;
    }
    if (IsComicPanelDrawn(comic, panel) != 0) {
        return 1;
    }
    if (comic->panelStarted[panel] != 0) {
        return 1;
    }
    return 0;
}
