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
