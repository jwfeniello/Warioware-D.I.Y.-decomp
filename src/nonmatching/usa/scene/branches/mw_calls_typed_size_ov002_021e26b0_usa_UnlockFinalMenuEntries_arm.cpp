typedef unsigned char u8;
struct Pair {
  int v[2];
};
struct Flags {
  u8 a : 1, b : 1, pushed : 1, ready : 1, pending : 1, c : 2, hidden : 1;
};
extern "C" {
extern int target_021a2c60;
extern u8 target_021a2d24[];
extern Pair target_021ef7c0[];
void target_021e97e8(u8 *, int, int), target_02011960(u8 *, int, int),
    target_021ecc44(u8 *, int), target_0200f274(u8 *, int),
    target_0204263c(u8 *), target_0200ea20(u8 *, int);
int target_02040094(u8 *, int), target_0202da58(u8 *);
}
extern "C" {
extern Pair target_020bfc00;
extern u8 target_021cad24[];
extern int target_021a5850;
int target_021e9774(u8 *, int);
void target_021e6104(u8 *);
}

extern "C" void ov002_021e26b0_usa_UnlockFinalMenuEntries(u8 *scene,
                                                          u8 *widget) {
  target_021cad24[0xb08] = 1;
  *(Pair *)(widget + 180) = target_020bfc00;
  target_021a5850 |= 0x20000;
  for (int i = 18; i <= 20; i++) {
    u8 *saved = target_021a2d24 + i + 0x2a82;
    if (!*saved)
      *(target_021a2d24 + i + 0x2a82) = 1;
    scene[i + 0x2dc54] = (*(target_021a2d24 + i + 0x2a82)) >= 1;
    int blocked = ((*saved) == 2) && !target_021e9774(scene, i);
    target_02011960(scene + 0xb044 + i * 368, blocked ? 1 : (*saved), 0);
    target_0200ea20(scene + 0xd5a4 + i * 368, (*saved) == 1);
  }
  scene[0x2dc53] |= 8;
  target_021e6104(scene);
}