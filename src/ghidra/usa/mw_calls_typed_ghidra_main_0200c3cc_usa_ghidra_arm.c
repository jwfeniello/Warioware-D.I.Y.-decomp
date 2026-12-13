/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMessageString main_0200c3cc_usa_ghidra
/* NAMES END */
#include "wwdiy/widget.h"

/* Returns message `id` (MESSAGE_ID(bank, index)), or 0 when its bank is
 * not loaded. The index is not checked. */
unsigned char *GetMessageString(MessageBank *banks, int id)
{
  int bank = MESSAGE_ID_BANK(id);
  if (banks->files[bank] == 0) {
    return 0;
  }
  return banks->strings[bank] + *(int *)(banks->entries[bank] + MESSAGE_ID_INDEX(id) * 4);
}
