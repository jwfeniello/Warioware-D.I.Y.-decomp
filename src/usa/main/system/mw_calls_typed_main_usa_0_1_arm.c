/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendCardCommandWaitReady main_02002c04_usa_typed
#define WriteCardCommand target_02002c8c
/* NAMES END */
#include "wwdiy/system.h"

int WriteCardCommand(unsigned char command, unsigned char address);

#define CONTROL_START_READ_WORD 0xA7000001   /* start, one word of data */

/* Sends a card command that answers with one word and waits until the word is
 * ready in CARD_DATA; the caller reads it there. `flags` is or-ed into the
 * control register. Returns 0 when the command could not be written. */
int SendCardCommandWaitReady(unsigned char command, int flags)
{
  if (WriteCardCommand(command, 0) == 0)
    return 0;
  CARD_CONTROL = flags | CONTROL_START_READ_WORD;
  while ((CARD_CONTROL & CARD_CONTROL_READY) == 0)
    ;
  return 1;
}
