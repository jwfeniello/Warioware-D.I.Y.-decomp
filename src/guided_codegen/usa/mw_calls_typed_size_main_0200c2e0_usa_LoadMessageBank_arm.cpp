typedef unsigned char u8;
struct Bank {
  u8 *info[61], *entries[61], *strings[61], *files[61];
};
extern "C" {
extern const char target_020c04cc[], *target_020c03d8[];
void target_0200136c(const char *), target_0200c390(Bank *, int);
u8 *target_02001304(const char *, int);
}

extern "C" void main_0200c2e0_usa_LoadMessageBank(Bank *bank, int id) {
  unsigned i;
  target_0200136c(target_020c04cc);
  if (id < 0 || id >= 61)
    return;
  target_0200c390(bank, id);
  u8 *file = target_02001304(target_020c03d8[id], 0);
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
