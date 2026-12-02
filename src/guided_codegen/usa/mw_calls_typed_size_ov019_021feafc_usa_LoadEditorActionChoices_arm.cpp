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
struct ByteFlags {
  unsigned char low : 7;
  unsigned char high : 1;
};

extern "C" void ov019_021feafc_usa_LoadEditorActionChoices(u8 *s, int refresh) {
  if (!refresh && (s[0x2b7f0] || s[0x2b7f2])) {
    (*(int *)(s + 178192)) = 0;
  } else {
    switch ((*(int *)(s + 177968))) {
    case 5:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 3), 0,
          1);
      break;
    case 6:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 7, 3), 0,
          1);
      break;
    case 7:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 10, 3), 0,
          1);
      break;
    case 15:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 2), 0,
          1);
      break;
    case 16:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 8), 0,
          1);
      break;
    case 18:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 2), 0,
          1);
      break;
    case 19:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 50, 2), 0,
          1);
      break;
    case 20:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 50, 2), 0,
          1);
      break;
    case 24:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 16, 8), 0,
          3);
      break;
    case 25:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b770 + (*(int *)(s + 178152)) * 8, 4, 8), 0,
          1);
      break;
    case 41:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 4), 0,
          1);
      break;
    case 42:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 3), 0,
          1);
      break;
    case 43:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 15, 3), 0,
          1);
      break;
    case 32:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 8, 2), 0,
          1);
      break;
    case 33:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 10, 2), 0,
          1);
      break;
    case 37:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 36, 2), 0,
          2);
      break;
    case 50:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 12, 3), 0,
          1);
      break;
    case 56:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          1);
      break;
    case 57:
      (*(int *)(s + 178192)) = target_021e389c(
          target_0202d690(s + 0x2b7a0 + (*(int *)(s + 178156)) * 12, 4, 8), 0,
          1);
      break;
    case 67:
      (*(int *)(s + 178192)) =
          target_0202d690(s + 0x2b848 + (*(int *)(s + 178152)), 0, 4) - 1;
      break;
    }
    if ((*(int *)(s + 178192)) < 0)
      (*(int *)(s + 178192)) = 0;
  }
  *(short *)(s + 0x2b82e) = 96;
  *(short *)(s + 0x2b830) = 64;
  int count = 0;
  switch ((*(int *)(s + 177968))) {
  case 5:
    count = 2;
    break;
  case 6:
    count = 2;
    break;
  case 7:
    count = 2;
    break;
  case 15:
    count = 2;
    break;
  case 16:
    count = 2;
    break;
  case 18:
    count = 2;
    break;
  case 19:
    count = 2;
    break;
  case 20:
    count = 2;
    break;
  case 24:
    count = 4;
    break;
  case 25:
    count = 2;
    break;
  case 32:
    count = 2;
    break;
  case 33:
    count = 2;
    break;
  case 37:
    count = 3;
    break;
  case 41:
    count = 2;
    break;
  case 42:
    count = 2;
    break;
  case 43:
    count = 2;
    break;
  case 50:
    count = 2;
    break;
  case 56:
    count = 2;
    break;
  case 57:
    count = 2;
    break;
  case 67:
    count = 2;
    break;
  }
  for (int i = 0; i < 4; i++) {
    u8 *b = s + 0x17940 + i * 368;
    {
      unsigned char flag = i >= count;
      ((ByteFlags *)(b + 32))->high = flag;
    }
    target_0200ea20(b, i < count);
  }
  switch ((*(int *)(s + 177968))) {
  case 5:
  case 33:
  case 41: {
    int available;
    u8 **const model = &target_021cb850;
    available = target_020313b4(*model);
    if (target_02030a34(*model, (*(int *)(s + 178024)), 0))
      available--;
    {
      unsigned char flag = available <= 0;
      ((ByteFlags *)(s + 96976))->high = flag;
    }
    break;
  }
  case 19:
  case 20: {
    int available;
    u8 **const model = &target_021cb850;
    available = target_020313b4(*model);
    if (target_02030a34(*model, (*(int *)(s + 178024)), 0))
      available--;
    {
      unsigned char flag = available <= 0;
      ((ByteFlags *)(s + 96608))->high = flag;
    }
    if (available <= 0 && (*(int *)(s + 178192)) == 0)
      (*(int *)(s + 178192)) = 1;
    break;
  }
  }
  target_0200ef78(s + 0x17f00, s + 0x17940 + (*(int *)(s + 178192)) * 368);
  target_022032e4(s, s + 0x17868, refresh, 1);
  switch ((*(int *)(s + 177968))) {
  case 5:
  case 6:
  case 7:
  case 15:
  case 16:
  case 18:
  case 19:
  case 20:
  case 25:
  case 32:
  case 33:
  case 41:
  case 42:
  case 43:
  case 50:
  case 57:
    target_02203818(s);
    break;
  case 37:
    target_02203ea0(s);
    break;
  case 24:
  case 56:
  case 67:
    target_02203d00(s);
    break;
  }
  switch ((*(int *)(s + 177968))) {
  case 5:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310872));
    break;
  case 6:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310865));
    break;
  case 7:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310868));
    break;
  case 15:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310856));
    break;
  case 16:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310855));
    break;
  case 18:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310848));
    break;
  case 19:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310846));
    break;
  case 20:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310847));
    break;
  case 24:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310851));
    break;
  case 25:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310843));
    break;
  case 32:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310831));
    break;
  case 33:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310830));
    break;
  case 37:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310825));
    break;
  case 41:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310822));
    break;
  case 42:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310816));
    break;
  case 43:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310819));
    break;
  case 50:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310833));
    break;
  case 56:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310839));
    break;
  case 57:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310811));
    break;
  case 67:
    target_02038ca0(s, s + 0x2528, target_0200c3cc(target_021a2760, 1310875));
    break;
  }
  target_021fc9c0(s);
  target_021ff8c8(s);
}
