/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeGeneratorCallbacksAndReset ov018_021f9904_usa_callback_state
#define LinkCastChildToSelfAndResetPos target_021f8604
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)(void *);
extern "C" void LinkCastChildToSelfAndResetPos(void *);
extern "C" void InvokeGeneratorCallbacksAndReset(u8 *self) {
  {
    Receiver *obj = *(Receiver **)(self + 0x8);
    if (obj && (*(Callback *)(self + 0x34ec)))
      (obj->*(*(Callback *)(self + 0x34ec)))(self);
  }
  {
    Receiver *obj = *(Receiver **)(self + 0x8);
    if (obj && (*(Callback *)(self + 0x34fc)))
      (obj->*(*(Callback *)(self + 0x34fc)))(self);
  }
  LinkCastChildToSelfAndResetPos(self);
}
