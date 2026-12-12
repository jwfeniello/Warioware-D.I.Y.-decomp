/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSoundTrackSelection ov018_021dfb8c_usa_PositionSoundTrackSelection
#define SelectTrackInstrument target_021defe8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_02207820[];
void SelectTrackInstrument(u8 *, u8 *);
}

extern "C" void PositionSoundTrackSelection(u8 *s, u8 *w) {
  int x, y;
  if (*(int *)(s + 0x8270) != 4) {
    SelectTrackInstrument(s, s + 0x458 + ((s[0x8275] % 8) + 10) * 0x170);
    x = *(int *)(target_02207820 + 0x290);
    y = *(int *)(target_02207820 + 0x294);
  } else {
    SelectTrackInstrument(s, s + 0x3eb0 + ((s[0x8275] % 8) + 1) * 0x170);
    x = *(int *)(target_02207820 + 0x130);
    y = *(int *)(target_02207820 + 0x134);
  }
  *(int *)(w + 0xa4) = x;
  *(int *)(w + 0xa8) = y;
}
