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
#include "src/guided_codegen/usa/member_callback.h"
struct ByteFlags {
  unsigned char low : 7, high : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
int target_02203634(u8 *);
void target_0200f084(u8 *, int, int, int, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord), target_021fe774(u8 *),
    target_0208c368(u8 *, int);
}

extern "C" void ov019_021fe0d0_usa_LoadEditorChoiceGrid(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    (*(int *)(s + 178188)) = 0;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 14:
      (*(int *)(s + 178188)) =
          target_021e389c(
              target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 0, 4),
              0, 6) -
          1;
      break;
    case 27:
      (*(int *)(s + 178188)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 8), 0,
          5);
      break;
    case 30:
      (*(int *)(s + 178188)) =
          target_021e389c(
              target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 0, 4),
              0, 7) -
          1;
      break;
    case 31:
      (*(int *)(s + 178188)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 4), 0,
          5);
      break;
    case 49:
      (*(int *)(s + 178188)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0,
          3);
      break;
    case 60:
      (*(int *)(s + 178188)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          7);
      break;
    case 61:
      (*(int *)(s + 178188)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 8), 0,
          7);
      break;
    case 62:
      (*(int *)(s + 178188)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          3);
      break;
    }
    if ((*(int *)(s + 178188)) == -1)
      (*(int *)(s + 178188)) = 0;
  }
  *(short *)(s + 0x2b82e) = 96;
  *(short *)(s + 0x2b830) = 64;
  int count = 0;
  switch ((*(int *)(s + 177968))) {
  case 14:
    count = 6;
    break;
  case 27:
    count = 6;
    break;
  case 30:
    count = 6;
    break;
  case 31:
    count = 6;
    break;
  case 49:
    count = 4;
    break;
  case 60:
    count = 8;
    break;
  case 61:
    count = 8;
    break;
  case 62:
    count = 4;
    break;
  }
  for (int i = 0; i < 10; i++) {
    u8 *b = s + 0x16898 + i * 368;
    ((ByteFlags *)(b + 32))->high = i >= count;
    target_0200ea20(b, i < count);
  }
  target_0200ef78(s + 0x176f8, s + 0x16898 + (*(int *)(s + 178188)) * 368);
  target_022032e4(s, s + 0x167c0, refresh, 1);
  if ((*(int *)(s + 177968)) == 31) {
    unsigned char active =
        target_020313b4(*(u8 **)(target_021cad24 + 0xb2c)) <= 1;
    ((ByteFlags *)(s + 0x16d08))->high = active;
    ((ByteFlags *)(s + 0x16fe8))->high = active;
  }
  target_0200f084(s + 0xd8d0, 256, target_02203634(s), 8, 4);
  target_0200ee5c(s + 0xd8d0, 0, target_020bfc00);
  switch ((*(int *)(s + 177968))) {
  case 14:
  case 27:
  case 30:
  case 60:
  case 61:
  case 62:
    target_02203818(s);
    break;
  case 31:
  case 49:
    target_02203ea0(s);
    break;
  }
  switch ((*(int *)(s + 177968))) {
  case 14:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310857));
    break;
  case 27:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310849));
    break;
  case 30:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310840));
    break;
  case 31:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310832));
    break;
  case 49:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310836));
    break;
  case 60:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310837));
    break;
  case 61:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310838));
    break;
  case 62:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310812));
    break;
  }
  target_021fc9c0(s);
  target_021fe774(s);
  if ((*(int *)(s + 177968)) == 61)
    target_0208c368(s + 0x29e8, 64);
}
