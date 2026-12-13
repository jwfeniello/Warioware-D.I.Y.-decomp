/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyChannelRecord main_020196a0_usa_linear_blocks
/* NAMES END */
#include "wwdiy/multiplayer.h"

/* Copies a record's kind, payload, aid, delay and interval (the padding
 * is not copied) and returns the destination. */
MpRecord *CopyChannelRecord(MpRecord *destination, const MpRecord *source) {
    destination->kind = source->kind;
    destination->u = source->u;
    destination->aid = source->aid;
    destination->delay = source->delay;
    destination->interval = source->interval;
    return destination;
}
