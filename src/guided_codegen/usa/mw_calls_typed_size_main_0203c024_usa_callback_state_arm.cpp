/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayCastSpriteAnimationAndSound main_0203c024_usa_callback_state
#define DynamicCast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)(void *);
extern "C" u8 target_020c0544[], target_020c0588[];
extern "C" u8 *DynamicCast(void *, void *, void *, int);
extern "C" void SetSpriteAnimationIndex(void *, short), PlaySoundEffect(void *, int);
extern "C" void PlayCastSpriteAnimationAndSound(u8 *self, u8 *p) {
  if (p)
    p = DynamicCast(p, target_020c0544, target_020c0588, -1);
  SetSpriteAnimationIndex(p + 0xc8, (short)(*(short *)(self + 0xb62a) + 1));
  self[0xb625] = 1;
  self[0x20] |= 0x80;
  {
    Receiver *obj = *(Receiver **)(self + 0x58);
    if (obj && (*(Callback *)(self + 0xb638)))
      (obj->*(*(Callback *)(self + 0xb638)))(self);
  }
  PlaySoundEffect(self + 0x6d8, 6);
}
