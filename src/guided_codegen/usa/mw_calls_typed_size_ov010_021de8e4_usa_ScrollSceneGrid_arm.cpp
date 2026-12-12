/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollSceneGrid ov010_021de8e4_usa_ScrollSceneGrid
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define StartInterpolationReversed target_0200c558
/* NAMES END */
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
extern u8 gScreens[];
void SetControlVisibility(void *, int);
int StartInterpolationReversed(int, int, int, int, int);
}

extern "C" void ScrollSceneGrid(u8 *s) {
  if ((*(int *)(s + 0x27324))) {
    --(*(int *)(s + 0x27324));
    (*(int *)(s + 0x27318)) =
        StartInterpolationReversed(16 - (*(int *)(s + 0x27324)), 0, 16,
                        (*(int *)(s + 0x2731c)), (*(int *)(s + 0x27320)));
    *(int *)(gScreens + 0xb4) = -(*(int *)(s + 0x27318));
    *(short *)(s + 0x6558) = (*(int *)(s + 0x27318));
    for (int i = 0; i < 120; ++i) {
      int off = i * 368;
      short x = *(short *)(s + off + 0x662c);
      if (x < -32 || x > 288) {
        SetControlVisibility((u8 *)((W *)(s + 0x661c)) + off, 0);
        SetControlVisibility(&((W *)(s + 0x661c))[i + 121], 0);
        SetControlVisibility(&((W *)(s + 0x661c))[i + 241], 0);
      } else {
        SetControlVisibility((u8 *)((W *)(s + 0x661c)) + off, 1);
        SetControlVisibility(&((W *)(s + 0x661c))[i + 121], 1);
        if (s[0x27328 + i])
          SetControlVisibility(&((W *)(s + 0x661c))[i + 241], 1);
      }
    }
    SetControlVisibility(s + 0x2734, 0);
    if (!(*(int *)(s + 0x27324)))
      SetControlVisibility(s + 0x2734, 1);
  }
  ((View *)(s + 56))->update(*(int *)(s + (*(int **)s)[-3] + 28));
}
