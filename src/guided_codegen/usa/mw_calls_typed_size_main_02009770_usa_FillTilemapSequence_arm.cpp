typedef unsigned short u16;
struct Tilemap {
  char pad[10];
  u16 width, height, format;
};
extern "C" {
u16 *target_020099ec(Tilemap *, unsigned, unsigned);
unsigned target_0200967c(Tilemap *, unsigned, unsigned);
void target_020094f0(Tilemap *, unsigned, unsigned, unsigned);
}

extern "C" void main_02009770_usa_FillTilemapSequence(Tilemap *map, unsigned x,
                                                      unsigned y, u16 tile,
                                                      unsigned width,
                                                      unsigned height) {
  int mode = map->format == 1 ? 1 : 2;
  if (mode != 1 && mode != 2)
    return;
  for (unsigned j = 0; j < height; j++) {
    u16 *p = target_020099ec(map, x, y + j);
    for (unsigned i = 0; i < width; i++)
      *p++ = tile++;
  }
}
