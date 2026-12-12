/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleRecordShuffle ov007_021e04d8_usa_ToggleRecordShuffle
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
#define BuildRecordPlayOrder target_021e3be4
#define ScrollSelectedRecordIntoView target_021e3f40
#define gRandom target_01ffe200
#define BuildRecordBankPlaylist target_021e39ac
#define CopyWordPair_021e16f4 target_021e16f4
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  int bank, slot;
};
extern "C" {
extern u8 gRandom[];
void ActivateButtonAndPlaySound(void *, void *, int, int, int),
    BuildRecordPlayOrder(void *, u8), ScrollSelectedRecordIntoView(void *),
    PlaySoundEffect(void *, int), BuildRecordBankPlaylist(void *, int),
    CopyWordPair_021e16f4(void *, void *);
int RandomRangeInclusive_01ff80b4(void *, int, int);
}

extern "C" void ToggleRecordShuffle(u8 *s, u8 *w) {
  Entry keep =
      *(Entry *)(s + 8 * (*(int *)(s + 4 * (*(int *)(s + 0x11c40)) + 0x11c44)) +
                 0x11388);
  if (s[0x11f3c]) {
    ActivateButtonAndPlaySound(s, w, 0, 2, 0);
    s[0x11f3c] = 0;
  } else {
    ActivateButtonAndPlaySound(s, w, 0, 1, 0);
    s[0x11f3c] = 1;
  }
  BuildRecordPlayOrder(s, s[0x11f3c]);
  for (int i = 0; i < *(int *)(s + 0x11384); i++) {
    if (keep.bank ==
            *(int *)(s + 8 * (*(int *)(s + 4 * i + 0x11c44)) + 0x11388) &&
        keep.slot ==
            *(int *)(s + 8 * (*(int *)(s + 4 * i + 0x11c44)) + 0x1138c))
      *(int *)(s + 0x11c40) = i;
  }
  ScrollSelectedRecordIntoView(s);
  if (s[0x11f3c])
    PlaySoundEffect(s + 0xf350, 52);
  else
    PlaySoundEffect(s + 0xf350, 53);
}
