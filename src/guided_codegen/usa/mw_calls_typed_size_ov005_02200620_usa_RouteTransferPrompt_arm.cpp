typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern u8 *target_021a2b90;
extern Callback target_020bfc00;
int target_020263b8(), target_020264d8(int), target_02026504(int),
    target_02200328(int), target_020264ac(int), target_020267f0(int),
    target_02026714(int);
void target_02200164(u8 *, Callback), target_02026418(int),
    target_02026800(int), target_02026724(int), target_02200344(u8 *, Callback),
    target_021fc004(u8 *, int, Callback), target_022003f0(u8 *);
}

extern "C" int ov005_02200620_usa_RouteTransferPrompt(u8 *s, Callback first,
                                                      Callback second) {
  int slot = target_020263b8();
  int pending = 0;
  int previous = *target_021a2b90;
  *target_021a2b90 = 0;
  if (target_020264d8(slot)) {
    int mode = target_02026504(slot);
    if (mode == 2 ? 1 : mode == 4 ? 1 : 0) {
      target_02200164(s, first);
      target_02026418(slot);
      return 1;
    }
    if (target_02200328(target_02026504(slot))) {
      target_02200164(s, target_020bfc00);
      return 1;
    }
    pending = 1;
  }
  if (!target_020264d8(slot) && target_020264ac(slot))
    return 0;
  if (second && (target_020267f0(slot) || target_02026714(slot))) {
    target_02026800(slot);
    target_02026724(slot);
    if (pending)
      target_02200164(s, second);
    else
      target_02200344(s, second);
    target_021fc004(s, 0, target_020bfc00);
    return 1;
  }
  if (previous) {
    target_02200344(s, second);
    target_021fc004(s, 0, target_020bfc00);
    return 1;
  }
  if (pending)
    target_022003f0(s);
  return 0;
}
