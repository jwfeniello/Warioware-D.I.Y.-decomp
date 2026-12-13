/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckCardNandLayout main_02003178_usa_PrepareCardTransfer
#define CloseCardRead target_02003314
#define ReadCardNandId target_02002e78
/* NAMES END */
#include "wwdiy/system.h"
extern "C" {
int ReadCardNandId(unsigned *, unsigned);
int CloseCardRead();
}

#define CARD_TIMEOUT 20

/* Checks the save layout read from the card header (ReadCardHeaderMemoryInfo
 * calls this): the chip must hold at least 128 MB, and the save area must
 * be set, must not start after the end of the read-only area (the two are
 * probably equal) and must start before the chip's end less 6 MB;
 * saveSize gets the rest.
 * Then reads the chip ID. Closes any open read and returns 1 on success;
 * on failure sets the error, 2 for the layout (and clears saveStart) and 4
 * for the ID. */
extern "C" int CheckCardNandLayout() {
  gCardNand.timeout = CARD_TIMEOUT;
  gCardNand.readAddress = gCardNand.saveStart;
  gCardNand.readOpen = 0;
  if (gCardNand.capacity < CARD_NAND_MIN_CAPACITY || !gCardNand.saveStart ||
      gCardNand.saveStart > gCardNand.romEnd) {
    gCardNand.saveStart = 0;
    CloseCardRead();
    gCardNand.error = 2;
    return 0;
  }
  gCardNand.capacity -= CARD_NAND_RESERVED;
  if (gCardNand.saveStart > gCardNand.capacity) {
    gCardNand.saveStart = 0;
    CloseCardRead();
    gCardNand.error = 2;
    return 0;
  }
  gCardNand.saveSize = gCardNand.capacity - gCardNand.saveStart;
  if (!ReadCardNandId(gCardNandId, gCardNand.romControl)) {
    CloseCardRead();
    gCardNand.error = 4;
    return 0;
  }
  gCardNand.progress = 0;
  gCardNand.status = 0;
  gCardNand.statusBits = 0;
  gCardNand.error = 0;
  CloseCardRead();
  gCardNand.error = 0;
  return 1;
}
