/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisableTransferSlotsAndAnimatePrompt ov005_021fa048_usa_member_update
#define StartTransferPromptWithSound target_021fb6cc
#define DisableAllTransferSlots target_0220193c
#define StartTransferPromptAnimation target_02202800
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void StartTransferPromptWithSound(void *), DisableAllTransferSlots(void *),
    StartTransferPromptAnimation(void *, Pair);
extern "C" Pair target_020bfc00;
extern "C" int MarkTransferPromptRequestAndCheckIdle(void *);
extern "C" u8 target_020c94f4[];
typedef void (Receiver::*Callback)();
extern "C" void DisableTransferSlotsAndAnimatePrompt(u8 *self) {
  if (!MarkTransferPromptRequestAndCheckIdle(self) || !self[0x2551])
    return;
  *(int *)(target_020c94f4 + 0xc8) = 0;
  *(int *)(target_020c94f4 + 0xc4) = 0;
  DisableAllTransferSlots(self);
  StartTransferPromptWithSound(self);
  StartTransferPromptAnimation(self, target_020bfc00);
  Receiver *obj = (Receiver *)self;
  Callback &cb = (*(Callback *)(self + 0x2560));
  (obj->*cb)();
}
