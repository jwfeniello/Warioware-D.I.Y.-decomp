/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBuiltinGameBPath main_0202d284_usa_lookup_mode
/* NAMES END */
#include "wwdiy/save.h"

#define gGameBFilePaths target_020ba060  /* "G/B/Bnn.GP" for nn = 00, 01, ... */
extern const char *gGameBFilePaths[];

/* Returns the ROM path of built-in file `index` ("G/B/Bnn.GP") for kind 0
 * (games), or 0 for the other kinds. */
const char *GetBuiltinGameBPath(int kind, int index) {
    switch (kind) {
    case SAVE_KIND_GAME:
        return gGameBFilePaths[index];
    case SAVE_KIND_RECORD:
    case SAVE_KIND_COMIC:
        break;
    }
    return 0;
}
