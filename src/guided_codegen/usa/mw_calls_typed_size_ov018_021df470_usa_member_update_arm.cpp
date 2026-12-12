/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectInstrumentSlotWithSound ov018_021df470_usa_member_update
#define PlaySoundEffect target_02005ba4
#define AnimateSoundSlotSelection target_021dff6c
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void PlaySoundEffect(void *, int), AnimateSoundSlotSelection(void *, void *);
typedef void (Receiver::*Callback)(void *);
extern "C" void SelectInstrumentSlotWithSound(u8 *self, u8 *other) {
  if (((unsigned)self[0x8274] >> 3) == other[0xbc])
    return;
  PlaySoundEffect(self + 0xc0, 7);
  Receiver *obj = (Receiver *)self;
  if ((*(Callback *)(self + 0x8284)) && (*(Receiver **)(self + 0x58)))
    ((*(Receiver **)(self + 0x58))->*(*(Callback *)(self + 0x8284)))(other);
  AnimateSoundSlotSelection(self, other);
}
