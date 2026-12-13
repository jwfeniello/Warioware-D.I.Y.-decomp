/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteCardCommand main_02002c8c_usa_WriteCardCommand
/* NAMES END */
#include "wwdiy/system.h"
typedef volatile unsigned char Reg8;

#define AUXSPICNT_CARD_ROM 0xC0    /* slot enabled, ROM (not SPI) mode */

/* Waits for the card to finish its transfer, then writes an 8-byte card
 * command, most significant byte first: `command` (the command byte and
 * its first argument bytes) and `argument`. Always returns 1. */
extern "C" int WriteCardCommand(unsigned command, unsigned argument) {
  while (CARD_CONTROL & CARD_CONTROL_BUSY) {
  }
  Reg8 *reg = CARD_REG_COMMAND;
  reg[0] = AUXSPICNT_CARD_ROM;
  reg[7] = command >> 24;
  reg[8] = command >> 16;
  reg[9] = command >> 8;
  reg[10] = command >> 0;
  reg[11] = argument >> 24;
  reg[12] = argument >> 16;
  reg[13] = argument >> 8;
  reg[14] = argument >> 0;
  return 1;
}
