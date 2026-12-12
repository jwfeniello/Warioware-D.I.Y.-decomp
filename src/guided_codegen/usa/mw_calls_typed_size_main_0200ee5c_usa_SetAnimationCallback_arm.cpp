/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationCallback main_0200ee5c_usa_SetAnimationCallback
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)(u8 *);
struct Key {
  unsigned short frame;
  u8 data[10];
};
extern "C" void SetAnimationActive(u8 *, int);

extern "C" void SetAnimationCallback(u8 *self, int first,
                                                       Callback callback) {
  if (first)
    *(Callback *)(self + 0xac) = callback;
  else
    *(Callback *)(self + 0xb4) = callback;
  SetAnimationActive(self, first);
}
