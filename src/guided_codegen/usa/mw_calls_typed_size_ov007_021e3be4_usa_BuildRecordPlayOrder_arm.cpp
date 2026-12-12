/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRecordPlayOrder ov007_021e3be4_usa_BuildRecordPlayOrder
#define CopyWordPair_021e16f4 target_021e16f4
#define gRandom target_01ffe200
#define BuildRecordBankPlaylist target_021e39ac
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define ActivateButtonAndPlaySound target_02037bd4
#define ScrollSelectedRecordIntoView target_021e3f40
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  int bank, slot;
};
extern "C" {
extern u8 gRandom[];
void ActivateButtonAndPlaySound(void *, void *, int, int, int),
    target_021e3be4(void *, u8), ScrollSelectedRecordIntoView(void *),
    PlaySoundEffect(void *, int), BuildRecordBankPlaylist(void *, int),
    CopyWordPair_021e16f4(void *, void *);
int RandomRangeInclusive_01ff80b4(void *, int, int);
}

extern "C" void BuildRecordPlayOrder(u8 *s, u8 shuffle) {
  for (int i = 0; i < 180; i++)
    *(int *)(s + i * 4 + 0x11c44) = i;
  BuildRecordBankPlaylist(s, *(int *)(s + 0x11380));
  if (shuffle) {
    for (int i = 0; i < *(int *)(s + 0x11384); i++) {
      int idx = RandomRangeInclusive_01ff80b4(gRandom, 0, *(int *)(s + 0x11384) - 1);
      Entry *a = (Entry *)(s + i * 8 + 0x11388);
      Entry *b = (Entry *)(s + 0x11388) + idx;
      Entry tmp = *a;
      CopyWordPair_021e16f4(a, b);
      CopyWordPair_021e16f4(b, &tmp);
    }
  }
}
