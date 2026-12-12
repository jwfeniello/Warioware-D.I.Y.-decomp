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

extern int NextMicrogameRandomValue();
extern int GetUtf8SequenceLength();
extern unsigned long long RuntimeU32Div();
extern signed char * GetMessageString();
extern u8 gRandom[];
extern u8 gMessageBank[];
extern void LoadMessageBank();
extern void FreeResourceSlot();
extern void MemCopyBytes();
extern void MemClear();

void PickRandomMessageFromBank54(char *destination)
{
  int randomValue;
  int entryIndex;
  unsigned char *text;
  int character;
  int characterBytes;
  int offset;
  char byte;
  char buffer[36];

  LoadMessageBank((void *)gMessageBank, 54);
  randomValue = NextMicrogameRandomValue((void *)gRandom);
  entryIndex = (int)(RuntimeU32Div(randomValue, 100) >> 32);
  text = (unsigned char *)GetMessageString((void *)gMessageBank, entryIndex + 0x360000);
  MemClear(buffer, 36);
  for (character = 0; character < 12; ++character)
  {
    characterBytes = GetUtf8SequenceLength(text);
    if (characterBytes == 0)
      break;
    for (offset = 0; offset < characterBytes; ++offset)
    {
      byte = *text++;
      buffer[3 * character + offset] = byte;
    }
  }
  MemCopyBytes(destination, buffer, 36);
  FreeResourceSlot((void *)gMessageBank, 54);
}
