/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferTransitionWithSound ov005_021faf08_usa_callback_state
#define gNoCallback target_020bfc00
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)();
extern "C" Pair target_02206310, gNoCallback;
extern "C" void ConfigureTransferTransition(void *, Pair, int, int, int),
    SetTransferPromptCallback(void *, int, Pair), PlaySoundEffectAlt(void *, int);
extern "C" void StartTransferTransitionWithSound(u8 *self, Callback handler) {
  PlaySoundEffectAlt(self + 0x4bb88, 15);
  if (self[0x2620]) {
    *(Callback *)(self + 0x2600) = handler;
    ConfigureTransferTransition(self, target_02206310, 0, 1, 0);
    SetTransferPromptCallback(self, 0, gNoCallback);
  } else {
    (((Receiver *)self)->*handler)();
  }
}
