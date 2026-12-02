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
int target_0200c3cc(u8 *, int), target_02206510(u8 *, int, int, int);
}
extern "C" {
int target_020310a4(u8 *, int, int);
void target_02203dd0(u8 *), target_021f1790(u8 *, int, int),
    target_021f6f14(u8 *), target_021f80f8(u8 *), target_021f9654(u8 *);
}
struct OptionFlag {
  unsigned char set : 1;
};

extern "C" void ov019_02200694_usa_LoadEditorOptionFields(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    (*(int *)(s + 178168)) = 2;
    (*(int *)(s + 178172)) =
        target_020310a4(*(u8 **)(target_021cad24 + 0xb2c),
                        (*(int *)(s + 178024)), (*(int *)(s + 178164)));
  } else {
    (*(int *)(s + 178200)) = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 8), 0,
        3);
    (*(int *)(s + 178168)) = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 20, 8), 0,
        2);
    (*(int *)(s + 178172)) = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 28, 8), 0,
        4);
  }
  (*(int *)(s + 178196)) = (*(int *)(s + 178024));
  if (target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          1) == 1)
    (*(int *)(s + 178200)) = (*(int *)(s + 178164));
  s[0x58] |= 128;
  target_022032e4(s, s + 0x1b518, refresh, 1);
  target_0200ef78(s + 0x1c170, s + 0x1b5f0 + (*(int *)(s + 178168)) * 368);
  target_0200ef78(s + 0x1c2e0,
                  s + 0x1b5f0 + ((*(int *)(s + 178172)) + 3) * 368);
  if (!((OptionFlag *)(s + 0xec2c))->set) {
    *(short *)(s + 0x2b82e) = 180;
    *(short *)(s + 0x2b830) = -19;
    target_02203dd0(s);
  }
  target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 0x14008f));
  target_021fc9c0(s);
  target_021f1790(s, (*(int *)(s + 178196)), (*(int *)(s + 178200)));
  target_021f6f14(s);
  target_021f80f8(s);
  target_021f9654(s);
}
