#include "wwdiy/widget.h"
#include "wwdiy/decls/main_system.h"

/* Frees the file of message bank `bank` if it is loaded. The bank's other
 * pointers are left as they are. */
extern "C" void FreeMessageBank(MessageBank *banks, int bank) {
  if (bank < 0 || bank >= MESSAGE_BANKS)
    return;
  if (banks->files[bank]) {
    FreeHeapLocked(banks->files[bank]);
    banks->files[bank] = 0;
  }
}
