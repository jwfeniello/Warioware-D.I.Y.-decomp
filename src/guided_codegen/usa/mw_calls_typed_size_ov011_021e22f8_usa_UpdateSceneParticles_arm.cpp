typedef unsigned char u8;
struct Slot {
  int state, timer;
  u8 data[76];
};
struct Event {
  u8 active, pad[3];
  int x, y, frame;
};
extern "C" {
extern int target_021e34fc[];
extern u8 target_01ffe200[];
void target_021e0318(u8 *, short, short), target_0200ea20(u8 *, int),
    target_0200aa2c(u8 *, int), target_021e17ac(u8 *, short, short, int);
int target_01ff80b4(u8 *, int, int);
}
struct Particle {
  u8 active, pad[3];
  int frame, x, y, vx, vy;
};
struct Particles {
  u8 before[0x14c00];
  Particle p[32];
};

extern "C" void ov011_021e22f8_usa_UpdateSceneParticles(u8 *s) {
  for (int i = 0; i < 32; i++) {
    u8 *active = s + i * 24 + 0x14c00;
    if (!s[i * 24 + 0x14c00])
      continue;
    (*(int *)(s + i * 24 + 0x14c08)) += (*(int *)(s + i * 24 + 0x14c10));
    (*(int *)(s + i * 24 + 0x14c0c)) += (*(int *)(s + i * 24 + 0x14c14));
    short x = (*(int *)(s + i * 24 + 0x14c08)) >> 12;
    short y = (*(int *)(s + i * 24 + 0x14c0c)) >> 12;
    u8 *sprite = s + 0x4334 + (i + 48) * 368;
    target_021e0318(sprite, x, y);
    target_0200ea20(sprite, 1);
    if (++(*(int *)(s + i * 24 + 0x14c04)) >= 48 || x < -8 || x > 264 ||
        y < -8 || y > 200) {
      *active = 0;
      target_0200ea20(sprite, 0);
    }
  }
}
