/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseCardRead main_02003314_usa_PollCardTransfer
#define SendCardCommand8B target_020030b4
#define WaitCardReady target_02003274
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
extern "C" {
int SendCardCommand8B(int), WaitCardReady(int);
}

/* Ends the open read of the save chip, if there is one (card command 0x8B)
 * and waits for the chip. Returns 1 when no read was open or the chip
 * became ready, 0 when the command failed or readOpen held another
 * value. */
extern "C" int CloseCardRead() {
  switch (gCardNand.readOpen) {
  case 0:
    return 1;
  case 1:
    if (!SendCardCommand8B(gCardNand.commandFlags))
      return 0;
    break;
  default:
    return 0;
  }
  gCardNand.readOpen = 0;
  return WaitCardReady(-1);
}
