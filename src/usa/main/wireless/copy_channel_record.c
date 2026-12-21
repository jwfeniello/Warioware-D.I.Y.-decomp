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
