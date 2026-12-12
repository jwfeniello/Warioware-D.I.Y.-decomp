/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFourCharacterLabel ov016_021e05c4_usa_SelectFourCharacterLabel
#define UpdateStorageNotificationState target_021e419c
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c24;
extern const char *UpdateStorageNotificationState;
extern u8 target_021a2760[];
void LoadMessageBank(u8 *, int), FreeResourceSlot(u8 *, int);
const char *GetMessageString(u8 *, int);
}

extern "C" void SelectFourCharacterLabel(u8 *, char *out,
                                                            const u8 *name) {
  if (target_021a2c24 == 2 || target_021a2c24 == 3) {
    if (out) {
      int i = 0;
      const char *text = UpdateStorageNotificationState;
      for (; i < 4; i++)
        *out++ = text[i];
    }
    return;
  }
  LoadMessageBank(target_021a2760, 32);
  int sum = 0;
  if (name) {
    for (int i = 0; i < 19; i++)
      sum += *name++;
    sum %= 100;
  }
  const char *text = GetMessageString(target_021a2760, 0x200000 + sum);
  if (out)
    for (int i = 0; i < 4; i++)
      *out++ = text[i];
  FreeResourceSlot(target_021a2760, 32);
}
