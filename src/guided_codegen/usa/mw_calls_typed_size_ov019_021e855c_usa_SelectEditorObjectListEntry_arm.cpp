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
struct Flags {
  u8 low : 3, focus : 1, high : 4;
};
extern "C" {
extern Action target_0220b5e0[];
int target_02206698(u8 *), target_02206510(u8 *, int, int, int);
void target_0200f144(u8 *, u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_02039864(u8 *), target_02203568(u8 *),
    target_02204278(u8 *, Binding), target_021fd5b0(u8 *, int, int, int),
    target_02005ba4(u8 *, int), target_02039d3c(u8 *);
}

extern "C" void ov019_021e855c_usa_SelectEditorObjectListEntry(u8 *s,
                                                               u8 *widget) {
  if (*(int *)(s + 0x2b814) == widget[188] - 1)
    return;
  int mode = *(int *)(s + 0x2b730);
  if (mode) {
    if (mode == 66) {
      if (target_02206698(s))
        return;
    } else if (target_02206510(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                               *(int *)(s + 0x2b808)))
      return;
  }
  *(int *)(s + 0x2b814) = widget[188] - 1;
  if (((Flags *)(s + 0xc1f0))->focus)
    target_0200f144(s + 0xc1d0, widget, 8, 4);
  else {
    target_0200ea20(s + 0xc1d0, 1);
    target_0200ef78(s + 0xc1d0, widget);
  }
  target_02039864(s);
  target_02203568(s);
  if (!*(int *)(s + 0x2b730)) {
    *(int *)(s + 0x2b768) = *(int *)(s + 0x2b814);
    target_02204278(s, static_cast<Binding>(target_0220b5e0[219]));
    target_021fd5b0(s, 0, 0, 1);
  }
  target_02005ba4(s + 0x29d8, 14);
  target_02039d3c(s);
}
