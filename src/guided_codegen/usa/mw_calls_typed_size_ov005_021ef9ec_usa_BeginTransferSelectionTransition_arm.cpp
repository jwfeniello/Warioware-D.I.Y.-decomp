typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00;
void target_02202e40(u8 *), target_0220193c(u8 *),
    target_0220185c(u8 *, int, int, int), target_021fbcd8(u8 *, Callback, int),
    target_02202800(u8 *, Callback);
}
extern "C" {
void target_021f46a4(u8 *), target_02202f1c(u8 *, int),
    target_021ef884(u8 *, int, int);
}

extern "C" void
ov005_021ef9ec_usa_BeginTransferSelectionTransition(u8 *s, Callback next) {
  target_0220193c(s);
  target_021fbcd8(s, next, 1);
  target_02202800(s, target_020bfc00);
  target_021f46a4(s);
  target_02202f1c(s, 0);
  target_021ef884(s, 0, 1);
}
