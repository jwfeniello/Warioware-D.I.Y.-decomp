/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBuiltinGameDPath main_0202d2b0_usa_lookup_mode
/* NAMES END */
#include "wwdiy/save.h"

#define gGameDFilePaths target_020ba0d8  /* "G/D/Dnn.GP" for nn = 00, 01, ... */
extern const char *gGameDFilePaths[];

/* Returns the ROM path of built-in file `index` ("G/D/Dnn.GP") for kind 0
 * (games), or 0 for the other kinds. */
const char *GetBuiltinGameDPath(int kind, int index) {
    switch (kind) {
    case SAVE_KIND_GAME:
        return gGameDFilePaths[index];
    case SAVE_KIND_RECORD:
    case SAVE_KIND_COMIC:
        break;
    }
    return 0;
}
