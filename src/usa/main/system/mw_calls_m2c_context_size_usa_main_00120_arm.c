/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCardReadIfClosed main_020033c8_usa_context
#define gCardNand target_020c94a8
#define CloseCardRead target_02003314
#define StartCardRead target_02003378
/* NAMES END */
#include "wwdiy/system.h"

int CloseCardRead();
int StartCardRead();

#define ERROR_ALREADY_OPEN 0x82
#define ERROR_SEEK 0x83

/* Opens a read at `address`. Fails, recording the error, when the chip does
 * not answer or a read is already open (which is closed). */
int OpenCardReadIfClosed(int address) {
    int opened;

    if (gCardNand.readOpen == 0) {
        if (StartCardRead(address) == 0) {
            gCardNand.error = ERROR_SEEK;
            opened = 0;
        } else {
            opened = 1;
        }
        return opened;
    }
    CloseCardRead();
    gCardNand.error = ERROR_ALREADY_OPEN;
    return 0;
}
