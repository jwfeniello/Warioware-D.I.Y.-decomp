typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
void target_021fff00(u8 *);
}

extern "C" void ov005_021fff34_usa_ConfigureTransferPrompt(u8 *s, int active,
                                                           int input,
                                                           Callback cb) {
  target_021fff00(s);
  s[0x28e81] = active;
  s[0x28e82] = active && input;
  *(Callback *)(s + 0x28e84) = cb;
}
