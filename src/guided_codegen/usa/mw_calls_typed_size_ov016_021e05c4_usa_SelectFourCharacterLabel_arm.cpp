/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFourCharacterLabel ov016_021e05c4_usa_SelectFourCharacterLabel
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gEditLock;
extern const char *target_021e419c;
extern u8 gMessageBank[];
void LoadMessageBank(u8 *, int), FreeResourceSlot(u8 *, int);
const char *GetMessageString(u8 *, int);
}

extern "C" void SelectFourCharacterLabel(u8 *, char *out,
                                                            const u8 *name) {
  if (gEditLock == 2 || gEditLock == 3) {
    if (out) {
      int i = 0;
      const char *text = target_021e419c;
      for (; i < 4; i++)
        *out++ = text[i];
    }
    return;
  }
  LoadMessageBank(gMessageBank, 32);
  int sum = 0;
  if (name) {
    for (int i = 0; i < 19; i++)
      sum += *name++;
    sum %= 100;
  }
  const char *text = GetMessageString(gMessageBank, 0x200000 + sum);
  if (out)
    for (int i = 0; i < 4; i++)
      *out++ = text[i];
  FreeResourceSlot(gMessageBank, 32);
}
