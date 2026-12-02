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
extern "C" {
int target_02031458(u8 *, int, int);
void target_021f6e88(u8 *), target_021fb330(u8 *);
}

extern "C" void ov019_0220044c_usa_LoadEditorFramePicker(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    for ((*(int *)(s + 178200)) = 0; (*(int *)(s + 178200)) < 4;
         (*(int *)(s + 178200))++) {
      if (target_02031458(*(u8 **)(target_021cad24 + 0xb2c),
                          (*(int *)(s + 178024)), (*(int *)(s + 178200))))
        break;
    }
    (*(int *)(s + 178168)) = 2;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 3:
    case 58:
      (*(int *)(s + 178200)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 8), 0,
          3);
      (*(int *)(s + 178168)) = 2;
      break;
    case 26:
      (*(int *)(s + 178200)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 12, 8), 0,
          3);
      (*(int *)(s + 178168)) = 2;
      break;
    }
  }
  (*(int *)(s + 178196)) = (*(int *)(s + 178024));
  (*(int *)(s + 178172)) =
      target_020310a4(*(u8 **)(target_021cad24 + 0xb2c), (*(int *)(s + 178024)),
                      (*(int *)(s + 178200)));
  s[0x58] |= 128;
  target_022032e4(s, s + 0x18070, refresh, 1);
  if (!((OptionFlag *)(s + 0xec2c))->set) {
    *(short *)(s + 0x2b82e) = 180;
    *(short *)(s + 0x2b830) = -19;
    target_02203dd0(s);
  }
  switch ((*(int *)(s + 177968))) {
  case 3:
  case 58:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 0x140090));
    break;
  case 26:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 0x14007a));
    break;
  }
  target_021fc9c0(s);
  target_021f1790(s, (*(int *)(s + 178196)), (*(int *)(s + 178200)));
  target_021f6e88(s);
  target_021f80b0(s);
  target_021fb330(s);
  target_021f9654(s);
}
