/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PickRandomMessageFromBank54 main_0203a708_usa_resource_names
#define gMessageBank target_021a2760
#define NextMicrogameRandomValue target_01ff8024
#define GetUtf8SequenceLength target_020011ec
#define RuntimeU32Div target_020b4174
#define GetMessageString target_0200c3cc
#define gRandom target_01ffe200
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define MemCopyBytes target_020a8c44
#define MemClear target_020b68d0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

/* Prototypes without parameter lists, as the matched code was compiled. */
extern int NextMicrogameRandomValue();
extern int GetUtf8SequenceLength();
extern unsigned long long RuntimeU32Div(); /* the remainder in the high word */
extern signed char * GetMessageString();
extern u8 gRandom[];
extern u8 gMessageBank[];
extern void LoadMessageBank();
extern void FreeResourceSlot();
extern void MemCopyBytes();
extern void MemClear();

#define RANDOM_BANK 54
#define RANDOM_BANK_ENTRIES 100
#define RANDOM_TEXT_CELLS 12           /* characters copied */
#define CELL_BYTES 3                   /* bytes per character cell (KEYBOARD_CELL_BYTES) */
#define MESSAGE_ID(bank, entry) (((bank) << 16) + (entry))

/* Picks one of the first 100 messages of bank 54 at random and writes up
 * to 12 of its characters into `destination` as 3-byte cells (36 bytes, a
 * keyboard's text). A keyboard's randomText function (Keyboard in
 * wwdiy/menu_ui.h), probably a random name. */
void PickRandomMessageFromBank54(char *destination)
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
  MemCopyBytes(destination, buffer, RANDOM_TEXT_CELLS * CELL_BYTES);
  FreeResourceSlot((void *)gMessageBank, RANDOM_BANK);
}
