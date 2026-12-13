/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeMessageBank main_0200c390_usa_FreeResourceSlot
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" void FreeHeapLocked(void *);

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
