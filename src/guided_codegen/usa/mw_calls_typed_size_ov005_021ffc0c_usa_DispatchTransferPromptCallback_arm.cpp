typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00;
}

extern "C" void ov005_021ffc0c_usa_DispatchTransferPromptCallback(u8 *s) {
  if ((*(Callback *)(s + 0x2590))) {
    (((Listener *)s)->*(*(Callback *)(s + 0x2590)))();
  }
  (*(Callback *)(s + 0x2590)) = target_020bfc00;
}
