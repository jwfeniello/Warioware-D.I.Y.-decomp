/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMessageBank main_0200c2e0_usa_LoadMessageBank
#define LoadTwoResources target_0200136c
#define FreeResourceSlot target_0200c390
#define LoadFile target_02001304
/* NAMES END */
typedef unsigned char u8;
struct Bank {
  u8 *info[61], *entries[61], *strings[61], *files[61];
};
extern "C" {
extern const char target_020c04cc[], *target_020c03d8[];
void LoadTwoResources(const char *), FreeResourceSlot(Bank *, int);
u8 *LoadFile(const char *, int);
}

extern "C" void LoadMessageBank(Bank *bank, int id) {
  unsigned i;
  LoadTwoResources(target_020c04cc);
  if (id < 0 || id >= 61)
    return;
  FreeResourceSlot(bank, id);
  u8 *file = LoadFile(target_020c03d8[id], 0);
  bank->files[id] = file;
  u8 *chunk = file + 32;
  for (i = 0; i < *(unsigned *)(file + 12); i++) {
    switch (*(unsigned *)chunk) {
    case 0x31464e49:
      bank->info[id] = chunk;
      bank->entries[id] = chunk + 16;
      break;
    case 0x31544144:
      bank->strings[id] = chunk + 8;
      break;
    }
    chunk += *(unsigned *)(chunk + 4);
  }
}
