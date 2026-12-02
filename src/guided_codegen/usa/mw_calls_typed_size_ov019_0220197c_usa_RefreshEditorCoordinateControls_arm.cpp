typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int target_0202d690(u8 *, int, int), target_021e389c(int, int, int),
    target_0202d6f8(u8 *, int, int), target_0200eed4(u8 *),
    target_02030a34(u8 *, int, int), target_02039dbc();
void target_022043bc(u8 *), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_02203498(u8 *, u8 *, int, int),
    target_02203568(u8 *), target_0200ee2c(u8 *, int), target_0200e360(u8 *),
    target_021f168c(u8 *, int), target_02005b84(u8 *, int),
    target_021f6a54(u8 *), target_021f72fc(u8 *), target_021f7370(u8 *),
    target_021f7d38(u8 *), target_021fab54(u8 *), target_021f8e24(u8 *);
}
struct Flags {
  unsigned char low : 7, active : 1;
};
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
void target_022032e4(u8 *, u8 *, int, int), target_021fb614(u8 *),
    target_02203818(u8 *), target_02038ca0(u8 *, u8 *, int),
    target_021fc9c0(u8 *), target_021f80b0(u8 *);
int target_0200c3cc(u8 *, int);
unsigned char target_02206510(u8 *, int, int, int);
}

extern "C" void
ov019_0220197c_usa_RefreshEditorCoordinateControls(u8 *s, int refresh) {
  if (!refresh) {
    if (s[0x2b7f0] || s[0x2b7f2]) {
      (*(short *)(s + 0x2b82e)) = 0;
      (*(short *)(s + 0x2b832)) = 1;
    } else {
      (*(short *)(s + 0x2b82e)) =
          target_0202d6f8(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 12, 8);
      (*(short *)(s + 0x2b832)) =
          target_0202d6f8(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 20, 8);
    }
  } else {
    (*(short *)(s + 0x2b82e)) =
        target_0202d6f8(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 12, 8);
    (*(short *)(s + 0x2b832)) =
        target_0202d6f8(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 20, 8);
  }
  short limit = ((*(u8 **)(target_021cad24 + 0xb2c))[0xe605] == 1 ? 2 : 1) * 32;
  if ((*(short *)(s + 0x2b82e)) > limit)
    (*(short *)(s + 0x2b82e)) = limit;
  if ((*(short *)(s + 0x2b832)) > limit)
    (*(short *)(s + 0x2b832)) = limit;
  target_022032e4(
      s,
      target_021e389c(
          target_0202d690(s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 4, 8), 0,
          1) == 0
          ? s + 0x1c450
          : s + 0x1d460,
      refresh, 1);
  target_021fb614(s);
  target_0200e360(s + 0x1ddd8);
  target_0200e360(s + 0x1e5e0);
  target_02203818(s);
  target_02038ca0(
      s, s + 0x2528,
      target_0200c3cc(
          target_021a2760,
          0x140085 + target_021e389c(
                         target_0202d690(
                             s + 0x2b770 + *(int *)(s + 0x2b7e8) * 8, 4, 8),
                         0, 1)));
  target_021fc9c0(s);
  target_021f80b0(s);
  {
    int active = target_02206510(s, *(int *)(s + 0x2b768),
                                 *(int *)(s + 0x2b76c), *(int *)(s + 0x2b808));
    s[117512] = (s[117512] & ~128) | ((active & 1) << 7);
  }
  {
    int active = target_02206510(s, *(int *)(s + 0x2b768),
                                 *(int *)(s + 0x2b76c), *(int *)(s + 0x2b808));
    s[121624] = (s[121624] & ~128) | ((active & 1) << 7);
  }
  {
    int active = target_02206510(s, *(int *)(s + 0x2b768),
                                 *(int *)(s + 0x2b76c), *(int *)(s + 0x2b808));
    s[121992] = (s[121992] & ~128) | ((active & 1) << 7);
  }
}
