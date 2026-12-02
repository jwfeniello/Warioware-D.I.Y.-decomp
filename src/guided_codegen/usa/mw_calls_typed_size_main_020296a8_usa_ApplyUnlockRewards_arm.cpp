typedef unsigned char u8;
typedef unsigned short u16;
struct SaveUnlocks {
  u8 reserved[0x2c31];
  u8 flag[120];
};
extern "C" {
extern signed char target_020b7c88[];
extern u8 target_01ffe200[];
void target_020b68d0(void *, unsigned);
unsigned target_01ff8024(void *);
u16 target_0202d3c4();
}

extern "C" int main_020296a8_usa_ApplyUnlockRewards(u8 *save) {
  int changed = 0;
  for (int i = 0; i < 120; ++i) {
    u8 stage = (save + i)[0x2c31];
    if ((u8)(stage + 255) <= 1) {
      stage += 2;
      int bank = target_020b7c88[i];
      int count = 0;
      (save + i)[0x2c31] = stage;
      if (bank != -1) {
        u8 choices[18];
        target_020b68d0(choices, 18);
        for (int j = 0; j < 18; ++j) {
          if (!(save + bank * 18 + j)[0x9af])
            choices[count++] = j + bank * 18;
        }
        if (count) {
          (save + i)[0x2c31] = stage + 2;
          int pick = choices[target_01ff8024(target_01ffe200) % count];
          (save + pick)[0x9af] = 1;
          ((u16 *)(save + 0x291a))[pick] = target_0202d3c4();
          changed = 1;
        }
      }
    }
  }
  return changed;
}
