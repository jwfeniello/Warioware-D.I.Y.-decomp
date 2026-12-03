typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00;
void target_021fff00(u8 *), target_021ffbb4(u8 *), target_021ffc0c(u8 *),
    target_021fc004(u8 *, int, Callback);
}

extern "C" void ov005_021ffb5c_usa_InitializeTransferPrompt(u8 *s,
                                                            Callback cb) {
  *(Callback *)(s + 0x2590) = cb;
  target_021fff00(s);
  target_021fc004(s, 0, target_020bfc00);
  target_021ffbb4(s);
  target_021ffc0c(s);
}
