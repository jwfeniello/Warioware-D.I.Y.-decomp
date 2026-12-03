typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00, target_02205740;
int target_021fc1d8(u8 *), target_021f0910(u8 *), target_02202b90(u8 *),
    target_022005a0(u8 *, Callback, Callback);
void target_021efc98(u8 *, int *, int *, int *, int),
    target_021f0680(u8 *, int), target_0220185c(u8 *, int, int, int);
}

extern "C" void ov005_021f19d4_usa_CheckTransferEntryAndOpenPrompt(u8 *s) {
  if (!target_021fc1d8(s))
    return;
  int entry = target_021f0910(s);
  if (entry) {
    int a = 0, b = 0, c = 0;
    target_021efc98(s, &a, &b, &c, entry);
    target_021f0680(s, entry);
    if (target_02202b90(s) && a <= 0 && b <= 0 && c <= 0)
      target_0220185c(s, 19, 0, 0);
  }
  target_022005a0(s, target_02205740, target_020bfc00);
}
