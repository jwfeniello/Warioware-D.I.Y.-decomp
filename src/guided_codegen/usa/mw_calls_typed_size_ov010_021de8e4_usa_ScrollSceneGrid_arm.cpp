typedef unsigned char u8;
struct W {
  u8 bytes[368];
};
struct View {
  virtual void f0();
  virtual void f1();
  virtual void f2();
  virtual void update(int);
};
extern "C" {
extern u8 target_020c94f4[];
void target_0200ea20(void *, int);
int target_0200c558(int, int, int, int, int);
}

extern "C" void ov010_021de8e4_usa_ScrollSceneGrid(u8 *s) {
  if ((*(int *)(s + 0x27324))) {
    --(*(int *)(s + 0x27324));
    (*(int *)(s + 0x27318)) =
        target_0200c558(16 - (*(int *)(s + 0x27324)), 0, 16,
                        (*(int *)(s + 0x2731c)), (*(int *)(s + 0x27320)));
    *(int *)(target_020c94f4 + 0xb4) = -(*(int *)(s + 0x27318));
    *(short *)(s + 0x6558) = (*(int *)(s + 0x27318));
    for (int i = 0; i < 120; ++i) {
      int off = i * 368;
      short x = *(short *)(s + off + 0x662c);
      if (x < -32 || x > 288) {
        target_0200ea20((u8 *)((W *)(s + 0x661c)) + off, 0);
        target_0200ea20(&((W *)(s + 0x661c))[i + 121], 0);
        target_0200ea20(&((W *)(s + 0x661c))[i + 241], 0);
      } else {
        target_0200ea20((u8 *)((W *)(s + 0x661c)) + off, 1);
        target_0200ea20(&((W *)(s + 0x661c))[i + 121], 1);
        if (s[0x27328 + i])
          target_0200ea20(&((W *)(s + 0x661c))[i + 241], 1);
      }
    }
    target_0200ea20(s + 0x2734, 0);
    if (!(*(int *)(s + 0x27324)))
      target_0200ea20(s + 0x2734, 1);
  }
  ((View *)(s + 56))->update(*(int *)(s + (*(int **)s)[-3] + 28));
}
