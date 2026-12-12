/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRecordBankPlaylist ov007_021e39ac_usa_BuildRecordBankPlaylist
#define SizeRecordListScrollThumb target_021e3b00
/* NAMES END */
typedef unsigned char u8;
extern "C" void SizeRecordListScrollThumb(void *);

extern "C" void BuildRecordBankPlaylist(u8 *s, int group) {
  *(int *)(s + 0x11384) = 0;
  if (group == 0) {
    for (int order = 0; order < 10; order++) {
      for (int bank = 0; bank < 10; bank++) {
        if (order == *(int *)(s + bank * 12 + 0xf368)) {
          for (int slot = 0; slot < 18; slot++) {
            if (s[bank * 810 + slot * 45 + 0xf408]) {
              *(int *)(s + (*(int *)(s + 0x11384)) * 8 + 0x11388) = bank;
              *(int *)(s + (*(int *)(s + 0x11384)) * 8 + 0x1138c) = slot;
              (*(int *)(s + 0x11384))++;
            }
          }
          break;
        }
      }
    }
  } else {
    int bank = group - 1;
    for (int slot = 0; slot < 18; slot++) {
      if (s[bank * 810 + slot * 45 + 0xf408]) {
        *(int *)(s + (*(int *)(s + 0x11384)) * 8 + 0x11388) = bank;
        *(int *)(s + (*(int *)(s + 0x11384)) * 8 + 0x1138c) = slot;
        (*(int *)(s + 0x11384))++;
      }
    }
  }
  *(int *)(s + 0x11938) = (*(int *)(s + 0x11384) - 5) * 16;
  if (*(int *)(s + 0x11938) < 0)
    *(int *)(s + 0x11938) = 0;
  SizeRecordListScrollThumb(s);
}
