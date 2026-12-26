typedef unsigned int u32;
typedef unsigned char u8;

/* Prototypes without parameter lists, as the matched code was compiled. */
extern int NextMicrogameRandomValue();
extern int GetUtf8SequenceLength();
extern unsigned long long RuntimeU32Div(); /* the remainder in the high word */
extern signed char * GetMessageString();
extern u8 gRandom[];
#include "wwdiy/decls/main_data.h"
extern void LoadMessageBank();
extern void FreeMessageBank();
extern void memcpy();
extern void MemClear();

#define RANDOM_BANK 54
#define RANDOM_BANK_ENTRIES 100
#define RANDOM_TEXT_CELLS 12           /* characters copied */
#define CELL_BYTES 3                   /* bytes per character cell (KEYBOARD_CELL_BYTES) */
#define MESSAGE_ID(bank, entry) (((bank) << 16) + (entry))

/* Picks one of the first 100 messages of bank 54 at random and writes up
 * to 12 of its characters into `destination` as 3-byte cells (36 bytes, a
 * keyboard's text). A keyboard's randomText function (Keyboard in
 * wwdiy/menu_ui.h): message bank 54: nicknames for the player. */
void PickRandomPlayerName(char *destination)
{
  int randomValue;
  int entryIndex;
  unsigned char *text;
  int character;
  int characterBytes;
  int offset;
  char byte;
  char buffer[RANDOM_TEXT_CELLS * CELL_BYTES];

  LoadMessageBank((void *)gMessageBank, RANDOM_BANK);
  randomValue = NextMicrogameRandomValue((void *)gRandom);
  entryIndex = (int)(RuntimeU32Div(randomValue, RANDOM_BANK_ENTRIES) >> 32);
  text = (unsigned char *)GetMessageString((void *)gMessageBank,
                                           MESSAGE_ID(RANDOM_BANK, entryIndex));
  MemClear(buffer, RANDOM_TEXT_CELLS * CELL_BYTES);
  for (character = 0; character < RANDOM_TEXT_CELLS; ++character)
  {
    characterBytes = GetUtf8SequenceLength(text);
    if (characterBytes == 0)
      break;
    for (offset = 0; offset < characterBytes; ++offset)
    {
      byte = *text++;
      buffer[CELL_BYTES * character + offset] = byte;
    }
  }
  memcpy(destination, buffer, RANDOM_TEXT_CELLS * CELL_BYTES);
  FreeMessageBank((void *)gMessageBank, RANDOM_BANK);
}
