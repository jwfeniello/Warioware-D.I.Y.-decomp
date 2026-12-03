typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 *target_021a2b34;
extern Callback target_022055f8;
int target_0201dffc(u8 *, int);
void target_02201b00(u8 *, Widget *, Callback);
}

extern "C" void
ov005_021fda48_usa_SelectAvailableTransferChannel(u8 *s, Widget *selected) {
  int found = 0;
  for (unsigned i = 0; i <= 2; i++) {
    if (selected == ((Widget *)(s + 0x94ac)) + i) {
      if (target_0201dffc(target_021a2b34, i)) {
        *(int *)(s + 0x25a4) = i;
        found = 1;
      }
      break;
    }
  }
  if (found) {
    target_02201b00(s, selected, target_022055f8);
    s[0x25a1] = 0;
  }
}
