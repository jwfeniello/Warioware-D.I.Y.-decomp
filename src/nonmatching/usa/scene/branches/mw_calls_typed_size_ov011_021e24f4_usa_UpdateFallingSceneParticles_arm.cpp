typedef unsigned char u8;
struct Particle {
  int x, y, dx, dy;
};
struct Field {
  u8 before[0x14f04];
  Particle items[24];
};
struct Sprite {
  u8 head[200], animation[168];
};
struct Sprites {
  u8 before[0xb70c];
  Sprite items[24];
};
extern "C" {
extern u8 target_01ffe200[];
int target_01ff80b4(u8 *, int, int);
void target_0200aa2c(u8 *, short), target_021e25f4(u8 *, int);
}

extern "C" void ov011_021e24f4_usa_UpdateFallingSceneParticles(u8 *s) {
  for (int i = 0; i < 24; i++) {
    Particle *p = &((Field *)s)->items[i];
    int scale = *(int *)(s + 0x150a8);
    int dy = (int)(((long long)((Field *)s)->items[i].dy * scale + 2048) >> 12);
    int dx = (int)(((long long)((Field *)s)->items[i].dx * scale + 2048) >> 12);
    ((Field *)s)->items[i].x += dx;
    ((Field *)s)->items[i].y += dy;
    int x = ((Field *)s)->items[i].x >> 12;
    int y = ((Field *)s)->items[i].y >> 12;
    if (y > 520) {
      target_021e25f4(s, i);
      x = p->x >> 12;
      y = p->y >> 12;
    }
    u8 *sprite = s + i * 368;
    if (y > 256) {
      *(short *)(sprite + 0xb878) = 24;
      *(short *)(sprite + 0xb720) = x;
      *(short *)(sprite + 0xb722) = y - 256;
    } else {
      *(short *)(sprite + 0xb878) = 40;
      *(short *)(sprite + 0xb720) = x;
      *(short *)(sprite + 0xb722) = y;
    }
  }
}