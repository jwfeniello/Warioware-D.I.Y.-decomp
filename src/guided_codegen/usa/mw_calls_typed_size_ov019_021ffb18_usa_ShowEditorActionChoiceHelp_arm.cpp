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
extern u8 target_021a0b0c[];
void target_021f884c(u8 *, int, int),
    target_02009770(u8 *, int, int, int, int, int);
}

extern "C" void ov019_021ffb18_usa_ShowEditorActionChoiceHelp(u8 *s, int n) {
  int highlighted = n == 4;
  switch ((*(int *)(s + 177968))) {
  case 5:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376468, highlighted);
    break;
  case 6:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376464, highlighted);
    break;
  case 7:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376466, highlighted);
    break;
  case 15:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376456, highlighted);
    break;
  case 16:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376454, highlighted);
    break;
  case 18:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376440, highlighted);
    break;
  case 19:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376436, highlighted);
    break;
  case 20:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376438, highlighted);
    break;
  case 24:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376448, highlighted);
    break;
  case 25:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376434, highlighted);
    break;
  case 32:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376338, highlighted);
    break;
  case 33:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376336, highlighted);
    break;
  case 37:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376333, highlighted);
    break;
  case 41:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376331, highlighted);
    break;
  case 42:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376327, highlighted);
    break;
  case 43:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376329, highlighted);
    break;
  case 50:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376346, highlighted);
    break;
  case 56:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376426, highlighted);
    break;
  case 57:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376319, highlighted);
    break;
  case 67:
    target_021f884c(s, (*(int *)(s + 178192)) + 1376470, highlighted);
    break;
  }
  target_02009770(target_021a0b0c, 4, highlighted ? 17 : 15, 0xd231, 24, 6);
}
