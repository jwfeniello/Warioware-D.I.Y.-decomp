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
#include "src/guided_codegen/usa/member_callback.h"
struct ToolFlags {
  unsigned char a : 3, active : 1;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void target_02032f98(u8 *, u8 *, int, int, int),
    target_02032fd8(u8 *, u8 *, int), target_02011960(u8 *, int, int),
    target_021fb9cc(u8 *, int, int, int), target_0200d49c(u8 *);
int target_02031b7c(u8 *, int, int), target_02030fec(u8 *, int);
}
struct Placement {
  u8 header[20];
  short x, y;
  u8 rest[256];
};
static inline void translate(Placement *dst, int x, int y) {
  dst->x = x - 128;
  dst->y = y - 96;
}

extern "C" void ov019_022008d0_usa_LoadEditorObjectPosition(u8 *s,
                                                            int refresh) {
  *(u8 **)(s + 0x2b9a0) = s + 0x5ed08;
  target_01ff9d5c(s + 0x2b99c);
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    switch ((*(int *)(s + 177968))) {
    case 34:
    case 44:
      (*(short *)(s + 0x2b82e)) =
          *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178676) / 4096;
      (*(short *)(s + 0x2b830)) =
          *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178680) / 4096;
      break;
    case 38:
      switch (target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 2), 0,
          1)) {
      case 0:
        (*(short *)(s + 0x2b82e)) =
            *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178676) / 4096;
        (*(short *)(s + 0x2b830)) =
            *(int *)((s + (*(int *)(s + 178024)) * 0x2a14) + 178680) / 4096;
        break;
      case 1:
        (*(short *)(s + 0x2b82e)) =
            target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 16, 10);
        (*(short *)(s + 0x2b830)) =
            target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 26, 10);
        break;
      }
      break;
    case 8:
      (*(short *)(s + 0x2b82e)) =
          96 +
          *(signed char *)((target_021cb850 + (*(int *)(s + 178024)) * 136) +
                           0xb189);
      (*(short *)(s + 0x2b830)) =
          64 +
          *(signed char *)((target_021cb850 + (*(int *)(s + 178024)) * 136) +
                           0xb18a);
      break;
    default:
      (*(short *)(s + 0x2b82e)) = 96;
      (*(short *)(s + 0x2b830)) = 64;
      break;
    }
  } else {
    switch ((*(int *)(s + 177968))) {
    case 8:
    case 11:
      (*(short *)(s + 0x2b82e)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 17, 10);
      (*(short *)(s + 0x2b830)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 27, 10);
      break;
    case 44:
    case 47:
      (*(short *)(s + 0x2b82e)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 22, 10);
      (*(short *)(s + 0x2b830)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 32, 10);
      break;
    case 34:
    case 36:
      (*(short *)(s + 0x2b82e)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 16, 10);
      (*(short *)(s + 0x2b830)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 26, 10);
      break;
    case 38:
      (*(short *)(s + 0x2b82e)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 38, 10);
      (*(short *)(s + 0x2b830)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 48, 10);
      break;
    case 54:
      (*(short *)(s + 0x2b82e)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 10);
      (*(short *)(s + 0x2b830)) =
          target_0202d6f8(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 22, 10);
      break;
    }
  }
  (*(int *)(s + 178216)) = 0;
  target_022032e4(s, s + 0x1ede8, refresh, 1);
  u8 *widget = s + 0x1f310;
  short px = (*(short *)(s + 0x2b82e)) + 32,
        py = (*(short *)(s + 0x2b830)) + 32;
  int object;
  u8 **const model = &target_021cb850;
  *(MemberCallbackRecord *)(s + 0x1f384) = target_020bfc00;
  target_02032f98(widget, (*model), (*(int *)(s + 178024)),
                  (*(int *)(s + 178164)), 0);
  *(short *)(s + 0x1f324) = px;
  *(short *)(s + 0x1f326) = py;
  target_0200ea20(s + 0x1f428, 0);
  object = -1;
  switch ((*(int *)(s + 177968))) {
  case 11:
    object = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 13, 4), 0,
        14);
    break;
  case 47:
    object = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 18, 4), 0,
        14);
    break;
  case 36:
    object = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 4), 0,
        14);
    break;
  case 54:
    object = target_021e389c(
        target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0,
        14);
    break;
  }
  target_0200ea20(s + 0x1f030, 0);
  if (object != -1) {
    target_0200ea20(s + 0x1f428, 1);
    target_02032fd8(s + 0x1f428, (*model), object);
    *(short *)(s + 0x1f4fc) =
        target_02031b7c((*model), (*(int *)(s + 178024)), object) ? 2 : 1;
    target_0200ea20(s + 0x1f030, 1);
    target_02011960(s + 0x1f030, 0, target_02030fec((*model), object));
  }
  target_02011960(s + 0x1f1a0, 0,
                  target_02030fec((*model), (*(int *)(s + 178024))));
  *(short *)(s + 0x1f1b4) = px;
  *(short *)(s + 0x1f1b6) = py;
  target_021fb9cc(s, (*(short *)(s + 0x2b82e)), (*(short *)(s + 0x2b830)), 0);
  if (object != -1) {
    u8 *table = s + 0x5ed20;
    u8 *src = table + *(int *)(s + 0x1f508) * 280;
    int ax = px + *(short *)(src + 20);
    int ay = py + *(short *)(src + 22);
    u8 *dst = table + (*(int *)(s + 178024)) * 280;
    *(short *)(dst + 20) = ax - 128;
    *(short *)(dst + 22) = ay - 96;
  }
  target_02203a44(s);
  int msg;
  switch ((*(int *)(s + 177968))) {
  case 44:
    msg = 1310820;
    break;
  case 47:
    msg = 1310818;
    break;
  case 34:
    msg = 1310829;
    break;
  case 36:
    msg = 1310828;
    break;
  case 38:
    msg = 1310824;
    break;
  case 54:
    msg = 1310814;
    break;
  default:
    msg = 0x140095;
    break;
  }
  target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, msg));
  target_021fc9c0(s);
  ((OptionFlag *)(s + 14308))->set = 1;
  ((OptionFlag *)(s + 15044))->set = 1;
  ((OptionFlag *)(s + 14676))->set = 0;
  ((OptionFlag *)(s + 15412))->set = 0;
  target_0200d49c(s + 0x394c);
  target_0200d49c(s + 0x3c2c);
  target_020168f8(s + 0x2b978);
  target_021f81ac(s, !((ToolFlags *)(s + 0x1f448))->active);
  {
    int active =
        target_02206510(s, (*(int *)(s + 178024)), (*(int *)(s + 178028)),
                        (*(int *)(s + 178184)));
    s[127792] = (s[127792] & ~128) | ((active & 1) << 7);
  }
  {
    int active =
        target_02206510(s, (*(int *)(s + 178024)), (*(int *)(s + 178028)),
                        (*(int *)(s + 178184)));
    s[126688] = (s[126688] & ~128) | ((active & 1) << 7);
  }
}
