typedef unsigned char u8;
struct Widget {
  u8 padding[20];
  short x, y;
  u8 middle[176], image[52];
  int speed;
  u8 tail[112];
};
struct Motion {
  int x, y, dx, dy;
};
extern "C" {
extern int target_021a2c44, target_020c0b70;
extern u8 target_020c94f4[], target_021ee920[], target_021ee5e8[];
void target_0200ea20(void *, int), target_0200aa2c(void *, short),
    target_0200aa6c(void *, int), target_021e920c(Widget *, short, short),
    target_02005bb0(u8 *, int), target_02005b84(u8 *, int),
    target_021e41c4(u8 *), target_021ed7c4(u8 *, int, u8 *, int),
    target_021ed69c(u8 *, int, u8 *, int), target_02005ba4(u8 *, int),
    target_021e42ec(u8 *, u8 *);
}
extern "C" {
extern u8 target_01ffe200[];
unsigned target_01ff8024(void *);
}

extern "C" void ov023_021eb904_usa_ShuffleStageSequence(u8 *s) {
  int deck[17];
  *(int *)(s + 284548) = 0;
  *(int *)(s + 284552) = 0;
  *(int *)(s + 284556) = 0;
  *(int *)(s + 286812) = 0;
  if (target_01ff8024(target_01ffe200) % 5 == 0)
    (*(int *)(s + 0x4605c)) = 1;
  unsigned roll = target_01ff8024(target_01ffe200) % 10;
  if (roll == 0)
    (*(int *)(s + 0x46030)) = 1;
  else if (roll <= 4)
    (*(int *)(s + 0x46030)) = 3;
  else if (roll <= 6)
    (*(int *)(s + 0x46030)) = 5;
  else {
    (*(int *)(s + 0x46030)) = 10;
    (*(int *)(s + 0x4605c)) = 2;
  }
  for (int i = 0; i < 17; i++)
    deck[i] = i;
  for (int i = 16; i > 0; i--) {
    int j = target_01ff8024(target_01ffe200) % (i + 1);
    int t = deck[i];
    deck[i] = deck[j];
    deck[j] = t;
  }
  if ((deck[0] == 1 || deck[0] == 4 || deck[0] == 6 || deck[0] == 9 ||
       deck[0] == 14))
    for (int i = 16; i >= 0; i--) {
      int t = deck[i];
      if (!(t == 1 || t == 4 || t == 6 || t == 9 || t == 14)) {
        deck[i] = deck[0];
        deck[0] = t;
        break;
      }
    }
  if ((target_01ff8024(target_01ffe200) & 1) && (*(int *)(s + 0x46030)) > 1)
    for (int i = 16; i >= 0; i--) {
      int t = deck[i];
      if ((t == 1 || t == 4 || t == 6 || t == 9 || t == 14)) {
        deck[i] = deck[(*(int *)(s + 0x46030)) - 1];
        deck[(*(int *)(s + 0x46030)) - 1] = t;
        break;
      }
    }
  for (int i = 0; i < (*(int *)(s + 0x46030)); i++)
    ((int *)(s + 0x46034))[i] = deck[i];
  *(int *)(s + 0x44f90) = (target_020c0b70 << 12) / 120;
  target_0200ea20(s + 0x44e94, 1);
  *(short *)(s + 0x44ea8) = 177;
  *(short *)(s + 0x44eaa) = 137;
  target_0200aa2c(s + 0x44f5c, 10);
  target_0200aa2c(s + 0x45858, 0);
  *(short *)(s + 0x457a4) = 48;
  *(short *)(s + 0x457a6) = 24;
  target_0200ea20(s + 0x45790, 0);
  target_02005b84(s + 0x411c8, 490);
}
