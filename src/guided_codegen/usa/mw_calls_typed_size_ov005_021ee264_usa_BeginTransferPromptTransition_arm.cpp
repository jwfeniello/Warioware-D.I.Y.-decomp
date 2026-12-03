typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00;
void target_02202e40(u8 *), target_0220193c(u8 *),
    target_0220185c(u8 *, int, int, int), target_021fbcd8(u8 *, Callback, int),
    target_02202800(u8 *, Callback);
}

extern "C" void
ov005_021ee264_usa_BeginTransferPromptTransition(u8 *s, Callback next) {
  target_02202e40(s);
  target_0220193c(s);
  target_0220185c(s, 2, 1, 1);
  target_021fbcd8(s, next, 0);
  target_02202800(s, target_020bfc00);
}
