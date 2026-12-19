/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMessageBanks main_0200c25c_usa_typed_bounded
/* NAMES END */
#include "wwdiy/widget.h"

/* The constructor of gMessageBank: no message file is loaded. */
void ClearMessageBanks(MessageBank *banks) {
    int i;

    for (i = 0; i < MESSAGE_BANKS; ++i) {
        banks->info[i] = 0;
        banks->entries[i] = 0;
        banks->strings[i] = 0;
        banks->files[i] = 0;
    }
}
