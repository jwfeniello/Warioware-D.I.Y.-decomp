/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTargetMotionMode ov011_021e1a54_usa_SetTargetMotionMode
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gRandom[];
extern const short FX_SinCosTable_[];
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}

extern "C" void SetTargetMotionMode(u8 *s, int i) {
  u8 *t = s + 0x1496c + i * 84;
  int n = (*(int *)(s + 0x14964));
  if (n < 3)
    (*(int *)(s + 0x14b68)) = 0;
  else if (n < 13)
    (*(int *)(s + 0x14b68)) = 1;
  else
    (*(int *)(s + 0x14b68)) = RandomRangeInclusive_01ff80b4(gRandom, 1, 2);
  if (*(int *)(t + 68) == 6) {
    (*(int *)(s + 0x14b68)) = 0;
    s[0x150bd] = 1;
  }
  switch ((*(int *)(s + 0x14b68))) {
  case 0:
    (*(int *)(s + 0x14b6c)) = *(int *)(t + 8) << 12;
    (*(int *)(s + 0x14b70)) = *(int *)(t + 12) << 12;
    (*(int *)(s + 0x14b74)) = 0;
    (*(int *)(s + 0x14b78)) = 0;
    break;
  case 1:
    (*(int *)(s + 0x14b6c)) = *(int *)(t + 8) << 12;
    (*(int *)(s + 0x14b70)) = *(int *)(t + 12) << 12;
    (*(int *)(s + 0x14b74)) = 0;
    (*(int *)(s + 0x14b78)) = 0;
    switch (RandomRangeInclusive_01ff80b4(gRandom, 0, 3)) {
    case 0:
      (*(int *)(s + 0x14b74)) = 8192;
      break;
    case 1:
      (*(int *)(s + 0x14b74)) = -8192;
      break;
    case 2:
      (*(int *)(s + 0x14b78)) = 8192;
      break;
    default:
      (*(int *)(s + 0x14b78)) = -8192;
      break;
    }
    break;
  case 3: {
    (*(int *)(s + 0x14b6c)) = *(int *)(t + 8) << 12;
    (*(int *)(s + 0x14b70)) = *(int *)(t + 12) << 12;
    int a = RandomRangeInclusive_01ff80b4(gRandom, 0, 65535);
    int idx = (a >> 4) * 2;
    (*(int *)(s + 0x14b74)) = FX_SinCosTable_[idx + 1] * 3;
    (*(int *)(s + 0x14b78)) = FX_SinCosTable_[idx] * 3;
    break;
  }
  case 4:
    (*(int *)(s + 0x14b6c)) = *(int *)(t + 8) << 12;
    (*(int *)(s + 0x14b70)) = *(int *)(t + 12) << 12;
    (*(int *)(s + 0x14b7c)) = RandomRangeInclusive_01ff80b4(gRandom, 0, 65535);
    (*(int *)(s + 0x14b80)) = RandomRangeInclusive_01ff80b4(gRandom, -128, 128);
    break;
  case 2:
    (*(int *)(s + 0x14b6c)) = *(int *)(t + 8) << 12;
    (*(int *)(s + 0x14b70)) = *(int *)(t + 12) << 12;
    break;
  }
}
