/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define fwide main_020ad0b8_usa_fwide
/* NAMES END */
#pragma optimize_for_size off
#include "wwdiy/nitro_libs.h"

enum { ORIENTATION_OPEN, ORIENTATION_BYTES, ORIENTATION_WIDE };

/* Settles whether a file holds bytes (below 0) or wide characters (above 0),
 * if that is still open, and returns what holds; 0 only asks. */
extern "C" int fwide(StdioFile *file, int orientation) {
    int result;

    if (!file || !file->mode.kind) {
        return 0;
    }
    switch (file->mode.orientation) {
    case ORIENTATION_OPEN:
        if (orientation > 0) {
            file->mode.orientation = ORIENTATION_WIDE;
        } else if (orientation < 0) {
            file->mode.orientation = ORIENTATION_BYTES;
        }
        result = orientation;
        break;
    case ORIENTATION_WIDE:
        result = 1;
        break;
    case ORIENTATION_BYTES:
        result = -1;
        break;
    }
    return result;
}
