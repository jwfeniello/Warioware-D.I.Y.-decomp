typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern u8 target_020c97d8[];
u8 *target_020059b4(u8 *);
int target_02202b90(u8 *), target_02200620(u8 *, Callback, Callback);
}

extern "C" int ov005_022005a0_usa_TryOpenTransferPrompt(u8 *s, Callback first,
                                                        Callback second) {
  if (!target_02202b90(s))
    return 0;
  if ((*(unsigned short *)(target_020059b4(target_020c97d8) + 4) ? 1 : 0))
    return 0;
  return target_02200620(s, first, second);
}
