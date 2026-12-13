/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMakerEditLock2Or4 ov012_021e9de8_usa_ghidra
#define gEditLock target_021a2c24
/* NAMES END */
typedef unsigned int uint;
#include "wwdiy/microgame_maker.h"

extern int gEditLock;

/* Returns whether the edit lock is MAKER_EDIT_2 or MAKER_EDIT_LESSON,
 * where parts can be locked one by one; the copy button is hidden then
 * (RefreshCreationModeStatusDisplay). */
int IsMakerEditLock2Or4(void)

{
  if (gEditLock == MAKER_EDIT_2) {
    return 1;
  }
  return (uint)(gEditLock == MAKER_EDIT_LESSON);
}
