/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FireWidgetCallbackAndPlaySound main_0203a394_usa_callback_event
#define PlaySoundEffect target_02005ba4
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" Pair gNoCallback;
extern "C" void PlaySoundEffect(void *, int);
extern "C" u8 target_021a2b3c[];
typedef void (Receiver::*Callback)(void *);
extern "C" void FireWidgetCallbackAndPlaySound(u8 *self) {
  *(int *)(self + 0x170) = 0;
  Receiver *obj = *(Receiver **)(self + 0x58);
  if (obj && (*(Callback *)(self + 0xb4))) {
    (obj->*(*(Callback *)(self + 0xb4)))(self);
  }
  PlaySoundEffect(self + 0xc0, 89);
  target_021a2b3c[5] |= 4;
}
