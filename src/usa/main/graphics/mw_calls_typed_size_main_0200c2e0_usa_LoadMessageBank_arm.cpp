/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMessageBank main_0200c2e0_usa_LoadMessageBank
#define gMessageBankFileNames target_020c03d8
#define LoadTwoResources target_0200136c
#define FreeMessageBank target_0200c390
#define LoadFile target_02001304
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
/* data_020c04cc "Data", the directory of the message files (probably);
 * data_020c03d8 the file names of the MESSAGE_BANKS banks. */
extern const char target_020c04cc[], *gMessageBankFileNames[];
void LoadTwoResources(const char *), FreeMessageBank(MessageBank *, int);
u8 *LoadFile(const char *, int);
}

/* Loads message bank `bank` (a BMG file) in place of the one loaded
 * before, and records where its INF1 entries and DAT1 strings are. */
extern "C" void LoadMessageBank(MessageBank *banks, int bank) {
  unsigned i;
  LoadTwoResources(target_020c04cc);
  if (bank < 0 || bank >= MESSAGE_BANKS)
    return;
  FreeMessageBank(banks, bank);
  u8 *file = LoadFile(gMessageBankFileNames[bank], 0);
  banks->files[bank] = file;
  u8 *block = file + BMG_HEADER_SIZE;
  for (i = 0; i < *(unsigned *)(file + BMG_BLOCK_COUNT); i++) {
    switch (((BmgBlock *)block)->magic) {
    case BMG_INF1:
      banks->info[bank] = block;
      banks->entries[bank] = block + BMG_INF1_ENTRIES;
      break;
    case BMG_DAT1:
      banks->strings[bank] = block + BMG_DAT1_DATA;
      break;
    }
    block += ((BmgBlock *)block)->size;
  }
}
