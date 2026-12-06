typedef unsigned char u8;
struct Scene;
typedef void (Scene::*CB)();
extern "C" {
extern int target_021a2b80;
extern CB target_02205fa0[];
extern CB target_020bfc00;

extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_021fff00(u8 *),
    target_021f9d50(u8 *, int, int, int, int, CB, CB, CB, CB, CB),
    target_021fc71c(u8 *, int, int), target_0200ea20(u8 *, int),
    target_02201cac(u8 *, int, int);
}

extern "C" void ov005_021e8f54_usa_OpenTransferSlotActionDialog(u8 *s, int mode,
                                                                int b, int c) {
  target_021fff00(s);
  target_021a2b80 = *(int *)(s + 0x25b8);
  CB n = target_020bfc00;
  target_021f9d50(s, 0, mode, b, c, target_02205fa0[139], target_02205fa0[140],
                  n, n, *(volatile CB *)&target_020bfc00);
  if (mode)
    target_021fc71c(s, target_0200c3cc(target_021a2760, 0x70034), 0);
  else {
    target_0200ea20(s + 0x45b4, 0);
    target_02201cac(s, 0, 1);
  }
}
