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
void target_02203ea0(u8 *), target_02203d00(u8 *), target_021ff8c8(u8 *);
int target_020313b4(u8 *);
}
extern "C" {
void target_021f6d74(u8 *, int, int, u8 *), target_021f7f9c(u8 *, int, u8 *),
    target_021ffb18(u8 *, int);
}
struct WidgetBits {
  unsigned char a : 3, focus : 1, b : 3, disabled : 1;
};

extern "C" void ov019_021ff8c8_usa_RefreshEditorActionFocus(u8 *s) {
  u8 disabled[4];
  int focus = 0;
  for (int i = 0; i < 4; i++) {
    u8 *b = s + 0x17940 + i * 368;
    disabled[i] = ((WidgetBits *)(b + 32))->disabled ? 1 : 0;
    if (((WidgetBits *)(b + 32))->focus)
      focus = i + 1;
  }
  int msg = -1;
  switch ((*(int *)(s + 177968))) {
  case 5:
    msg = 1310968;
    break;
  case 6:
    msg = 1310964;
    break;
  case 7:
    msg = 1310966;
    break;
  case 15:
    msg = 1311137;
    break;
  case 16:
    msg = 1311129;
    break;
  case 18:
    msg = 1311077;
    break;
  case 19:
    msg = 1311073;
    break;
  case 20:
    msg = 1311075;
    break;
  case 24:
    msg = 1311116;
    break;
  case 25:
    msg = 1311062;
    break;
  case 32:
    msg = 1310945;
    break;
  case 33:
    msg = 1310943;
    break;
  case 37:
    msg = 1310931;
    break;
  case 41:
    msg = 1310923;
    break;
  case 42:
    msg = 1310915;
    break;
  case 43:
    msg = 1310917;
    break;
  case 50:
    msg = 1310953;
    break;
  case 56:
    msg = 1311046;
    break;
  case 57:
    msg = 1310889;
    break;
  case 67:
    msg = 1311163;
    break;
  }
  if (focus) {
    target_021f6d74(s, focus, msg, disabled);
    target_021f7f9c(s, focus, disabled);
    target_021ffb18(s, focus);
  }
}
