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
void target_01ff9d5c(u8 *), target_021f908c(u8 *), target_02203a44(u8 *),
    target_021fc8a0(u8 *), target_020168f8(u8 *), target_021f81ac(u8 *, int),
    target_022018bc(u8 *);
}
extern "C" {
void target_02203c30(u8 *), target_021f7084(u8 *), target_021f8464(u8 *);
}

extern "C" void ov019_02201d1c_usa_LoadEditorRegionMode(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2]))
    (*(int *)(s + 178208)) = 2;
  else {
    switch ((*(int *)(s + 177968))) {
    case 40:
      (*(int *)(s + 178208)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 62, 3), 0,
          4);
      break;
    case 52:
      (*(int *)(s + 178208)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 55, 3), 0,
          4);
      break;
    case 55:
      (*(int *)(s + 178208)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 32, 10), 0,
          4);
      break;
    }
  }
  if ((*(int *)(s + 177968)) == 52) {
    s[0x2b82c] = 1;
    s[0x2b83e] = 0;
    *(short *)(s + 178222) =
        target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 15, 10);
    *(short *)(s + 178224) =
        target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 25, 10);
    *(short *)(s + 178226) =
        target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 35, 10);
    *(short *)(s + 178228) =
        target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 45, 10);
  }
  target_022032e4(s, s + 0x20948, refresh, 1);
  target_0200ef78(s + 0x21150, s + 0x20a20 + (*(int *)(s + 178208)) * 368);
  if ((*(int *)(s + 177968)) == 52) {
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178692) = 3;
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178712) = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0, 3);
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178716) = 0;
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178696) =
        (*(int *)(s + 178208));
  }
  switch ((*(int *)(s + 177968))) {
  case 40:
  case 55:
    target_02203c30(s);
    break;
  case 52:
    target_021f908c(s);
    target_02203a44(s);
    break;
  }
  target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 0x14006a));
  target_021fc9c0(s);
  target_021f7084(s);
  target_021f8464(s);
}
