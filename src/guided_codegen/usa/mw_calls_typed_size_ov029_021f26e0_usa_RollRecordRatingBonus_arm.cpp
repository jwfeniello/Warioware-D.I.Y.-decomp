/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RollRecordRatingBonus ov029_021f26e0_usa_RollRecordRatingBonus
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff8090 target_01ff8090
#define ClampU16 target_021f27e4
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 gSaveManager[], target_021f2c2c[], gRandom[],
    target_021f2c80[3][20][12];
unsigned RandomRangeInclusive_01ff8090(u8 *, int, int);
void ClampU16(u16 *, int, int);
}

extern "C" unsigned char
RollRecordRatingBonus(u8 *record, int, int day) {
  u8 tries = target_021f2c2c[(*(u16 *)(gSaveManager + 38)) % 84];
  int successes = 0;
  int penalty = RandomRangeInclusive_01ff8090(gRandom, 0, 10);
  u16 group = *(u16 *)(record + 236);
  ClampU16(&group, 0, 2);
  u16 item = *(u16 *)(record + 234);
  ClampU16(&item, 0, 19);
  int chance = target_021f2c80[group][item][day / 7] - penalty;
  if (chance < 1)
    chance = 1;
  if (chance > 100)
    chance = 100;
  for (int i = 0; i < tries; i++) {
    if (RandomRangeInclusive_01ff8090(gRandom, 0, 99) < chance)
      ++successes;
  }
  return successes;
}
