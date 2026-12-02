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

extern "C" void ov019_02201284_usa_LoadEditorRegionBounds(u8 *s, int refresh) {
  *(u8 **)(s + 0x2b9a0) = s + 0x5ed08;
  target_01ff9d5c(s + 0x2b99c);
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    s[0x2b82c] = 0;
    s[0x2b83e] = 0;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 9:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 17, 10);
      *(short *)(s + 178224) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 27, 10);
      *(short *)(s + 178226) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 37, 10);
      *(short *)(s + 178228) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 47, 10);
      break;
    case 22:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          target_0202d6f8(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 10, 10);
      *(short *)(s + 178224) =
          target_0202d6f8(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 20, 10);
      *(short *)(s + 178226) =
          target_0202d6f8(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 30, 10);
      *(short *)(s + 178228) =
          target_0202d6f8(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 40, 10);
      break;
    case 45:
      s[0x2b82c] = 1;
      s[0x2b83e] = 0;
      *(short *)(s + 178222) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 22, 10);
      *(short *)(s + 178224) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 32, 10);
      *(short *)(s + 178226) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 42, 10);
      *(short *)(s + 178228) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 52, 10);
      break;
    case 51:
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
      break;
    default:
      s[0x2b82c] = 0;
      s[0x2b83e] = 0;
      break;
    }
  }
  (*(int *)(s + 178216)) = 0;
  target_022032e4(s, s + 0x1f540, refresh, 1);
  *(short *)(s + 0x1f632) = 128;
  *(short *)(s + 0x1f634) = 96;
  if ((*(int *)(s + 177968)) == 51) {
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178692) = 3;
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178712) = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0, 3);
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178716) = 0;
    *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178696) = 2;
  }
  if ((*(int *)(s + 177968)) == 9 || (*(int *)(s + 177968)) == 45 ||
      (*(int *)(s + 177968)) == 51) {
    target_021f908c(s);
    target_02203a44(s);
  } else
    target_02203a44(s);
  switch ((*(int *)(s + 177968))) {
  case 9:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310870));
    break;
  case 22:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310845));
    break;
  case 45:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310821));
    break;
  case 51:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310834));
    break;
  }
  target_021fc9c0(s);
  target_021fc8a0(s);
  target_020168f8(s + 0x2b978);
  target_021f81ac(s, 1);
  target_022018bc(s);
  int active = target_02206510(s, (*(int *)(s + 178024)),
                               (*(int *)(s + 178028)), (*(int *)(s + 178184)));
  s[0x1f638] = (s[0x1f638] & ~128) | ((active & 1) << 7);
}
