typedef unsigned char u8;
struct Point {
  int x, y;
};
extern "C" {
extern u8 *target_021cb850;
void target_0200ea20(u8 *, int), target_02032f98(u8 *, u8 *, int, int, int),
    target_02011960(u8 *, int, int), target_021fb548(u8 *);
int target_02031458(u8 *, int, int);
}

extern "C" {
extern u8 target_021cad24[], target_021a2d24[];
}
struct Storage {
  u8 pad[0xb2c];
  u8 *record;
};

extern "C" void ov019_021f9654_usa_RefreshAnimationFrameControls(u8 *s) {
  target_0200ea20(s + 0x10ed0, 1);
  target_02032f98(s + 0x10ed0, (*(u8 **)(target_021a2d24 + 0x28b2c)),
                  *(int *)(s + 0x2b768), *(int *)(s + 0x2b818), 0);
  *(int *)(s + 0x10fc0) = *(int *)(s + 0x2b7f8);
  *(int *)(s + 0x10fc4) = *(int *)(s + 0x2b7fc);
  int n = target_02031458((*(u8 **)(target_021a2d24 + 0x28b2c)),
                          *(int *)(s + 0x2b768), *(int *)(s + 0x2b818));
  for (int i = 0; i < 4; ++i)
    target_02011960(s + 0xff00 + (i + 6) * 368, 0, i < n ? 0 : 8);
  target_02011960(s + 0x107a0, 0, 4);
  target_021fb548(s);
}
