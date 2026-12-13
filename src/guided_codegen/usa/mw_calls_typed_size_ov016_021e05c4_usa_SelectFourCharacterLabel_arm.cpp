/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeShipCode ov016_021e05c4_usa_SelectFourCharacterLabel
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define gShipFiles target_021e419c
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/ship_screen.h"
typedef unsigned char u8;
extern "C" {
extern int gEditLock;
/* The first word of data_ov016_021e419c (the screen's file name table):
 * the string "wari". */
extern const char *gShipFiles;
extern u8 gMessageBank[];
void LoadMessageBank(u8 *, int), FreeResourceSlot(u8 *, int);
const char *GetMessageString(u8 *, int);
}

/* Writes the creation's four-letter code to `out`: "wari" for jobs and
 * lessons, otherwise the MesgBCode message picked by the sum of the brand
 * name's bytes, % 100. */
extern "C" void MakeShipCode(ShipScreen *, char *out,
                                         const u8 *name) {
  if (gEditLock == SHIP_EDIT_JOB || gEditLock == SHIP_EDIT_LESSON) {
    if (out) {
      int i = 0;
      const char *text = gShipFiles;
      for (; i < SHIP_CODE_BYTES; i++)
        *out++ = text[i];
    }
    return;
  }
  LoadMessageBank(gMessageBank, SHIP_BANK_CODES);
  int sum = 0;
  if (name) {
    for (int i = 0; i < SHIP_NAME_BYTES; i++)
      sum += *name++;
    sum %= 100;
  }
  const char *text = GetMessageString(gMessageBank, SHIP_MSG_CODE + sum);
  if (out)
    for (int i = 0; i < SHIP_CODE_BYTES; i++)
      *out++ = text[i];
  FreeResourceSlot(gMessageBank, SHIP_BANK_CODES);
}
