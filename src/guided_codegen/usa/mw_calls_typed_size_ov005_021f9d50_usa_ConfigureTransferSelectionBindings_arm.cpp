typedef unsigned char u8;
struct Scene;
typedef void (Scene::*Binding)();
extern "C" {
extern Binding target_02204fa0[];
extern int target_021a2b80;
int target_021ea9f4(u8 *);
void target_02201bec(u8 *, int, int), target_0220193c(u8 *),
    target_0220185c(u8 *, int, int, int), target_021fce78(u8 *, int, int, int),
    target_021fcbf4(u8 *, int, int, int, int), target_0200ea20(u8 *, int),
    target_021fa5b0(u8 *, int), target_02201e48(u8 *, int, int, int),
    target_02201cac(u8 *, int, int);
}

extern "C" void ov005_021f9d50_usa_ConfigureTransferSelectionBindings(
    u8 *s, u8 picking, u8 show, u8 keep, u8 deferred, Binding action0,
    Binding action1, Binding action2, Binding action3, Binding action4) {
  *(Binding *)(s + 0x2560) = action0;
  *(Binding *)(s + 0x2568) = action1;
  *(Binding *)(s + 0x2570) = action2;
  *(Binding *)(s + 0x2578) = action3;
  *(Binding *)(s + 0x2580) = action4;
  if (!deferred) {
    int clear = 0;
    if (!show && !keep)
      clear = 1;
    if (show) {
      target_02201bec(s, 1, s[0x25f6]);
      target_0220193c(s);
      if (picking) {
        int index = target_021ea9f4(s) ? 15 : 1;
        ((Binding *)(s + 0x28d54))[index] = target_02204fa0[111];
        target_0220185c(s, index, 1, 1);
      }
      int index = target_021ea9f4(s) ? 18 : 2;
      Binding action;
      if (!picking)
        action = target_02204fa0[297];
      else
        action = *(Binding *)(s + 0x2580);
      ((Binding *)(s + 0x28d54))[index] = action;
      target_0220185c(s, index, 1, 1);
      int category = target_021a2b80;
      *(int *)(s + 0x25c8) = category;
      target_021fce78(s, category, 0, 1);
      target_021fcbf4(s, !picking, 1, *(int *)(s + 0x25c8), -1);
      if (picking && *(int *)(s + 0x22b84) < 0) {
        target_0220185c(s, 18, 0, 1);
        target_0220185c(s, 2, 0, 1);
      }
      target_0200ea20(s + 0x6bec, 0);
      target_021fa5b0(s, 1);
    }
    if (clear) {
      target_0200ea20(s + 0x191f4, 0);
      target_02201e48(s, 0, 0, 0);
      target_02201cac(s, 0, 1);
    }
  }
}
