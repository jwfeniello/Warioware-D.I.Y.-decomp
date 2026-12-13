/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePendingTransferPrompt ov005_021e4c8c_usa_UpdatePendingTransferPrompt
#define InitializeTransferChannel target_021ff3b8
#define ConfigureTransferPrompt target_021fff34
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_02205fa0[];
void InitializeTransferChannel(u8 *), ConfigureTransferPrompt(u8 *, int, int, Callback);
}

extern "C" void UpdatePendingTransferPrompt(u8 *s) {
  InitializeTransferChannel(s);
  if (**(u8 **)(s + 0x28e7c)) {
    ConfigureTransferPrompt(s, 1, 0, target_02205fa0[51]);
    *(Callback *)(s + 0x2588) = target_02205fa0[50];
  }
}
