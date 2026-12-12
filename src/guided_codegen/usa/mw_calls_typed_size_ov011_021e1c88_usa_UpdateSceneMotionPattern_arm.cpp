/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneMotionPattern ov011_021e1c88_usa_UpdateSceneMotionPattern
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gRandom[];
extern int target_021e34fc[];
extern short FX_SinCosTable_[];
int RandomRangeInclusive_01ff80b4(u8 *, int, int);
}

extern "C" void UpdateSceneMotionPattern(u8 *s, int i) {
  u8 *p = s + 0x1496c + i * 84;
  int floor = 4 - target_021e34fc[(*(int *)(p + 0x44))];
  if ((*(int *)(p + 0x44)) == 6)
    floor += 32;
  switch ((*(int *)(s + 0x14b68))) {
  case 0:
  case 5:
  default:
    break;
  case 1:
  case 3:
    (*(int *)(s + 0x14b6c)) += (*(int *)(s + 0x14b74));
    if ((*(int *)(s + 0x14b6c)) < (48 * 4096)) {
      (*(int *)(s + 0x14b6c)) = (48 * 4096);
      (*(int *)(s + 0x14b74)) *= -1;
    }
    if ((*(int *)(s + 0x14b6c)) > (208 * 4096)) {
      (*(int *)(s + 0x14b6c)) = (208 * 4096);
      (*(int *)(s + 0x14b74)) *= -1;
    }
    (*(int *)(s + 0x14b70)) += (*(int *)(s + 0x14b78));
    if ((*(int *)(s + 0x14b70)) < (floor * 4096)) {
      (*(int *)(s + 0x14b70)) = (floor * 4096);
      (*(int *)(s + 0x14b78)) *= -1;
    }
    if ((*(int *)(s + 0x14b70)) > (160 * 4096)) {
      (*(int *)(s + 0x14b70)) = (160 * 4096);
      (*(int *)(s + 0x14b78)) *= -1;
    }
    break;
  case 4: {
    (*(int *)(s + 0x14b80)) += RandomRangeInclusive_01ff80b4(gRandom, -128, 128);
    (*(int *)(s + 0x14b7c)) += (*(int *)(s + 0x14b80));
    while ((*(int *)(s + 0x14b7c)) > 65535)
      (*(int *)(s + 0x14b7c)) -= 65536;
    while ((*(int *)(s + 0x14b7c)) < 0)
      (*(int *)(s + 0x14b7c)) += 65536;
    int bounced = 0;
    (*(int *)(s + 0x14b6c)) +=
        2 * FX_SinCosTable_[((*(int *)(s + 0x14b7c)) >> 4) * 2 + 1];
    if ((*(int *)(s + 0x14b6c)) < (48 * 4096)) {
      (*(int *)(s + 0x14b6c)) = (48 * 4096);
      bounced = 1;
    }
    if ((*(int *)(s + 0x14b6c)) > (208 * 4096)) {
      (*(int *)(s + 0x14b6c)) = (208 * 4096);
      bounced = 1;
    }
    (*(int *)(s + 0x14b70)) +=
        2 * FX_SinCosTable_[((*(int *)(s + 0x14b7c)) >> 4) * 2];
    if ((*(int *)(s + 0x14b70)) < (floor * 4096)) {
      (*(int *)(s + 0x14b70)) = (floor * 4096);
      bounced = 1;
    }
    if ((*(int *)(s + 0x14b70)) > (160 * 4096)) {
      (*(int *)(s + 0x14b70)) = (160 * 4096);
      bounced = 1;
    }
    if (bounced) {
      (*(int *)(s + 0x14b7c)) += 32768;
      (*(int *)(s + 0x14b80)) *= -1;
    }
    break;
  }
  case 2:
    if ((*(int *)(p + 0x04)) < (*(int *)(p + 0x3c)) - 60 &&
        (*(int *)(p + 0x04)) % 45 == 0) {
      int x = RandomRangeInclusive_01ff80b4(gRandom, 48, 208);
      int y = RandomRangeInclusive_01ff80b4(gRandom, floor, 160);
      (*(int *)(s + 0x14b6c)) = x * 4096;
      (*(int *)(s + 0x14b70)) = y * 4096;
    }
    break;
  }
  (*(int *)(p + 0x08)) = (*(int *)(s + 0x14b6c)) >> 12;
  (*(int *)(p + 0x0c)) = (*(int *)(s + 0x14b70)) >> 12;
  (*(int *)(p + 0x24)) = (*(int *)(p + 0x08));
  (*(int *)(p + 0x28)) = (*(int *)(p + 0x0c));
}
