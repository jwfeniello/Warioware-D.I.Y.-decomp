/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunTransferPromptCallback_2578 ov005_021fa4a4_usa_member_update
#define StartTransferPromptWithSound target_021fb6cc
#define DisableAllTransferSlots target_0220193c
#define StartTransferPromptAnimation target_02202800
#define gNoCallback target_020bfc00
#define ReplaceTransferPromptCallback target_021fc664
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void StartTransferPromptWithSound(void *), DisableAllTransferSlots(void *),
    StartTransferPromptAnimation(void *, Pair);
extern "C" Pair gNoCallback;
extern "C" Pair target_02205848;
extern "C" int ReplaceTransferPromptCallback(void *, Pair);
typedef void (Receiver::*Callback)();
extern "C" void RunTransferPromptCallback_2578(u8 *self) {
  if (!ReplaceTransferPromptCallback(self, target_02205848) || !self[0x2551])
    return;
  StartTransferPromptWithSound(self);
  DisableAllTransferSlots(self);
  StartTransferPromptAnimation(self, gNoCallback);
  Receiver *obj = (Receiver *)self;
  Callback &cb = (*(Callback *)(self + 0x2578));
  (obj->*cb)();
}
