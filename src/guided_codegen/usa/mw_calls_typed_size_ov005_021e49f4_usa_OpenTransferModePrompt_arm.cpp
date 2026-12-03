typedef unsigned char u8;
class Scene;
typedef void (Scene::*Callback)();
extern "C" {
extern Callback target_02205fa0[], target_02204fa0[];
void target_021e4ba4(u8 *), target_021fa784(u8 *, int),
    target_0220185c(u8 *, int, int, int),
    target_021fbd50(u8 *, int, Callback, int);
}

extern "C" void ov005_021e49f4_usa_OpenTransferModePrompt(u8 *s) {
  Callback next = target_02205fa0[58];
  switch (*(int *)(s + 0x25e4)) {
  case 0:
    target_021e4ba4(s);
    return;
  case 1:
    next = target_02205fa0[57];
    break;
  case 2:
    next = target_02204fa0[245];
    break;
  }
  target_021fa784(s, 2);
  target_0220185c(s, 0, 0, 0);
  target_0220185c(s, 12, 0, 0);
  target_021fbd50(s, 0, next, 1);
}
