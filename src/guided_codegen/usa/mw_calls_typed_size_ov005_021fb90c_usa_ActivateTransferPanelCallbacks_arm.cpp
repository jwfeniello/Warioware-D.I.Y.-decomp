typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action target_02204fa0[], target_02205fa0[];
void target_021fb8d0(u8 *, u8 *), target_0200ea20(u8 *, int);
}

extern "C" void ov005_021fb90c_usa_ActivateTransferPanelCallbacks(u8 *s,
                                                                  int page) {
  *(int *)(s + 0x28d4c) = page;
  u8 *panel = 0;
  target_021fb8d0(s, s + 0x6cc4);
  target_021fb8d0(s, s + 0x6d9c);
  switch (*(int *)(s + 0x28d4c)) {
  case 1:
    panel = s + 0x6d9c;
    break;
  case 0:
    panel = s + 0x6cc4;
    break;
  }
  *(Binding *)(panel + 92) = static_cast<Binding>(target_02204fa0[266]);
  *(Binding *)(panel + 172) = static_cast<Binding>(target_02205fa0[93]);
  target_0200ea20(panel, 1);
}
