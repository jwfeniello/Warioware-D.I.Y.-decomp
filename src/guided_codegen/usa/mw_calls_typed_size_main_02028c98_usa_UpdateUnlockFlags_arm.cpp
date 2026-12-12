/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateUnlockFlags main_02028c98_usa_UpdateUnlockFlags
#define IsUnlockRowComplete target_02029620
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
int IsUnlockRowComplete(u8 *, int, int);
extern int target_020b7b98[];
extern unsigned target_020b7b64[];
extern unsigned target_020b7bf4[];
extern unsigned target_020b7c34[];
extern unsigned target_020b7c4c[];
extern unsigned target_020b7c1c[];
extern unsigned target_020b7c64[];
extern unsigned target_020b7bb8[];
extern unsigned target_020b7bcc[];
extern unsigned target_020b7be0[];
extern unsigned target_020b7c08[];
extern unsigned target_020b7ba8[];
extern unsigned target_020b7b88[];
extern unsigned target_020b7b6c[];
extern unsigned target_020b7b78[];
}
struct UnlockFlags {
  u8 flag[120];
};
struct UnlockSave {
  u8 reserved[0x2c31];
  UnlockFlags unlock;
};

extern "C" int UpdateUnlockFlags(u8 *save) {
  int changed = 0;
  for (int i = 0; i < 5; ++i) {
    u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[1];
    if (!flag && IsUnlockRowComplete(save, 0, i)) {
      flag = 1;
      changed = 1;
    }
  }
  if (!save[0x2c37]) {
    int all = 1;
    for (int i = 0; i < 22; ++i) {
      if (i != 7 && i != 8 && (i < 9 || i > 17) && i != 21 &&
          !(save + i)[0x2a82]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save[0x2c37] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c38]) {
    if (*(u16 *)(save + 0x2a98) >= 40) {
      save[0x2c38] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c39]) {
    if (*(u16 *)(save + 0x2a9e) >= 40) {
      save[0x2c39] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c3a]) {
    if (*(u16 *)(save + 0x2aa4) >= 40) {
      save[0x2c3a] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c3b]) {
    if (*(u16 *)(save + 0x2aaa) >= 40) {
      save[0x2c3b] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c3c]) {
    if (*(u16 *)(save + 0x2ab0) >= 40) {
      save[0x2c3c] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c3d]) {
    if (*(u16 *)(save + 0x2ab6) >= 60) {
      save[0x2c3d] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c3e]) {
    if (*(u16 *)(save + 0x2abc) >= 30) {
      save[0x2c3e] = 1;
      changed = 1;
    }
  }
  for (int i = 0; i < 5; ++i) {
    u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[14];
    if (!flag && IsUnlockRowComplete(save, 1, i)) {
      flag = 1;
      changed = 1;
    }
  }
  if (!save[0x2c44]) {
    int all = 1;
    for (int i = 0; i < 90; ++i) {
      if (!(save + i)[0xa0e]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save[0x2c44] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c45]) {
    int all = 1;
    for (int i = 89; i >= 0; --i) {
      if (!((u16 *)(save + 0x6e0))[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save[0x2c45] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c46]) {
    int all = 1;
    for (int i = 89; i >= 0; --i) {
      if (!((u16 *)(save + 0x796))[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save[0x2c46] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c47]) {
    int all = 1;
    for (int i = 89; i >= 0; --i) {
      if (!((u16 *)(save + 0x84c))[i]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save[0x2c47] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c5d]) {
    int value = 0;
    for (int j = 0; j < 30; ++j)
      if ((save + j)[0xa6d] == 3)
        ++value;
    for (int i = 0; i < 4; ++i) {
      if (value < target_020b7b98[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[41];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c5f]) {
    unsigned value = *(unsigned *)(save + 0x2cbc);
    for (int i = 0; i < 2; ++i) {
      if (value < target_020b7b64[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[45];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c64]) {
    unsigned value = 0;
    for (int j = 0; j < 32; ++j)
      if ((save + j)[0xa94] == 3)
        ++value;
    for (int i = 0; i < 5; ++i) {
      if (value < target_020b7bf4[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[47];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c6a]) {
    unsigned value = *(unsigned *)(save + 0x6bc);
    for (int i = 0; i < 6; ++i) {
      if (value < target_020b7c34[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[52];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c70]) {
    unsigned value = *(unsigned *)(save + 0x6c0);
    for (int i = 0; i < 6; ++i) {
      if (value < target_020b7c4c[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[58];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c76]) {
    unsigned value = *(unsigned *)(save + 0x6c4);
    for (int i = 0; i < 6; ++i) {
      if (value < target_020b7c1c[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[64];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c7d]) {
    unsigned value = *(unsigned *)(save + 0x2cb0);
    for (int i = 0; i < 7; ++i) {
      if (value <= target_020b7c64[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[70];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c82]) {
    unsigned value = *(unsigned *)(save + 0x2cb4);
    for (int i = 0; i < 5; ++i) {
      if (value <= target_020b7bb8[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[77];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c87]) {
    unsigned value = *(unsigned *)(save + 0x2cb8);
    for (int i = 0; i < 5; ++i) {
      if (value <= target_020b7bcc[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[82];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c88]) {
    int all = 1;
    for (int i = 0; i < 60; ++i) {
      if (!(save + i)[0x2bb1]) {
        all = 0;
        break;
      }
    }
    if (all) {
      save[0x2c88] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c89]) {
    if (*(unsigned *)(save + 0x2cc4)) {
      save[0x2c89] = 1;
      changed = 1;
    }
  }
  if (!save[0x2c8e]) {
    unsigned value = *(unsigned *)(save + 0x2cc0);
    for (int i = 0; i < 5; ++i) {
      if (value < target_020b7be0[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[89];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c93]) {
    unsigned value = *(unsigned *)(save + 0x2ccc);
    for (int i = 0; i < 5; ++i) {
      if (value < target_020b7c08[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[94];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c97]) {
    unsigned value = *(unsigned *)(save + 0x2cd0);
    for (int i = 0; i < 4; ++i) {
      if (value < target_020b7ba8[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[99];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2c9f]) {
    unsigned value = *(unsigned *)(save + 0x2cd4);
    for (int i = 0; i < 4; ++i) {
      if (value < target_020b7b88[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[107];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2ca2]) {
    unsigned value = *(unsigned *)(save + 0x2cc8);
    for (int i = 0; i < 3; ++i) {
      if (value < target_020b7b6c[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[111];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2ca6]) {
    unsigned value = save[0x2cd8];
    for (int i = 0; i < 4; ++i) {
      if (value < target_020b7b78[i])
        break;
      u8 &flag = ((UnlockFlags *)(save + i + 0x2c31))->flag[114];
      if (!flag) {
        flag = 1;
        changed = 1;
      }
    }
  }
  if (!save[0x2ca7] && save[0x2b24] == 2) {
    save[0x2ca7] = 1;
    changed = 1;
  }
  return changed;
}
