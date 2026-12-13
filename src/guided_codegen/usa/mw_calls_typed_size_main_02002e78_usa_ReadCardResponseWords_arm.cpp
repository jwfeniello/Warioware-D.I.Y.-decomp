/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardNandId main_02002e78_usa_ReadCardResponseWords
#define WriteCardCommand target_02002c8c
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef unsigned int u32;
extern "C" int WriteCardCommand(u32, u32);

/* Sends card command 0x94 and reads its 128-word reply, keeping words 6-9
 * in `out` (CardNandState.id). Returns 0 when the command cannot be sent,
 * else 1. */
extern "C" int ReadCardNandId(unsigned *out, unsigned flags) {
  if (!WriteCardCommand(CARD_CMD_READ_ID, 0))
    return 0;
  CARD_CONTROL = flags | CARD_CONTROL_START_READ;
  for (int i = 0; i < CARD_PAGE_WORDS; ++i) {
    while (!(CARD_CONTROL & CARD_CONTROL_READY)) {
    }
    unsigned value = CARD_DATA;
    if (i > 5 && i < 10)
      *out++ = value;
  }
  while (CARD_CONTROL & CARD_CONTROL_BUSY) {
  }
  return 1;
}
