typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern u8 target_021a2760[];
void target_021ea214(u8 *), target_021eae58(u8 *, int),
    target_021eaeac(u8 *, int), target_02039814(u8 *, int),
    target_021e6f48(u8 *, int), target_021e973c(u8 *), target_021e9834(u8 *);
int target_0200c3cc(u8 *, int);
}
struct Bar {
  u8 data[0x114];
};
struct W {
  u8 head[200], image[168];
};
struct F {
  u8 low : 1, middle : 6, high : 1;
};
extern "C" {
extern u8 target_020c0b57;
extern const u8 target_021fb13c[];
void target_021eadfc(u8 *), target_021ea1b8(u8 *), target_021ea350(u8 *),
    target_021ea40c(u8 *), target_021e9dac(u8 *), target_021ea7ec(u8 *),
    target_021eaa44(u8 *), target_021eac94(u8 *), target_021eaf00(u8 *),
    target_021eaf3c(u8 *), target_021eb0cc(u8 *), target_021eb444(u8 *),
    target_0208c240(int, int), target_0200ea20(void *, int),
    target_0203956c(u8 *, int, int), target_0200aa2c(u8 *, short),
    target_0200d814(u8 *),
    target_0200d75c(u8 *, unsigned short, short, short, short, int),
    target_021dee6c(u8 *, u8 *), target_021eae58(u8 *, int),
    target_021eaeac(u8 *, int), target_02005ba4(u8 *, int);
}

extern "C" void ov018_021eb670_usa_SelectMusicEditorTrack(u8 *s, int track) {
  if (track == target_021a2c48)
    return;
  if (target_020c0b57) {
    target_0208c240(target_021a2c48 + 11, 0);
    for (int i = 0; i < 5; ++i)
      target_0200ea20(&((W *)(s + 0x6214))[44 + i], 0);
  }
  target_0203956c(s, target_0200c3cc(target_021a2760, 0x130070 + track), 0);
  ((F *)(s + 0x2b5c))->low = track != 4;
  ((F *)(s + 0x2b50))->high = track == 4;
  if (track == 4 && target_021a2c48 != 4)
    for (int i = 0; i < 14; ++i)
      target_0200aa2c(((W *)(s + 0x1bb3c))[i].image, i + 83);
  if (track != 4 && target_021a2c48 == 4)
    for (int i = 0; i < 25; ++i)
      target_0200aa2c(((W *)(s + 0x1d034))[i].image,
                      target_021fb13c[i] * 2 + 248);
  target_021a2c48 = track;
  target_021eadfc(s);
  target_0200aa2c(s + 0x4f14, 273);
  u8 *w = s + 0x6384;
  target_0200d814(w + 36);
  target_0200d75c(w + 36, 0, -1, 0, *(short *)(w + 58), 4);
  target_0200d75c(w + 36, 16, -1, 0, target_021a2c48 * 24, 0);
  if (*(int *)(s + 0x2b744) == 2) {
    ((F *)(s + 0x3fd8))->low = 1;
    ((F *)(s + 0x4148))->low = 0;
    ((F *)(s + 0x42b8))->low = 0;
  }
  int selected = *(int *)(s + 0x2bf1c) != *(int *)(s + 0x2bf20);
  if (selected)
    target_021ea1b8(s);
  *(int *)(s + 0x2b724) = target_021a2c48;
  target_021dee6c(s + 0x234b4, s + 0x359c);
  target_021ea350(s);
  target_021ea40c(s);
  if (selected)
    target_021e9dac(s);
  target_021ea7ec(s);
  target_021eaa44(s);
  target_021eac94(s);
  target_021eae58(s, 0);
  target_021eaeac(s, 0);
  target_021eaf00(s);
  target_021eaf3c(s);
  target_021eb0cc(s);
  target_021eb444(s);
  target_02005ba4(s + 0x2347c, 85);
}
