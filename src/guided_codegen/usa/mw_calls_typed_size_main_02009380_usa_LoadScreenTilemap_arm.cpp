typedef unsigned char u8;
typedef unsigned short u16;
struct Tilemap {
  int pad;
  u8 *data;
  u16 reserved, width, height, format;
};
struct Screen {
  u16 width, height, color, format;
  unsigned bytes;
  u8 tiles[1];
};
extern "C" {
void *target_02001304(const char *, int), *target_02002730(unsigned, int);
void target_0200274c(void *), target_02095860(void *, void *),
    target_020885a0(void *, Screen **), target_02008cb4(Tilemap *, u16, u16),
    target_02008f1c(Tilemap *, int, void *, int, unsigned);
}

extern "C" void main_02009380_usa_LoadScreenTilemap(Tilemap *map,
                                                    const char *path, int dest,
                                                    int compressed) {
  void *file = target_02001304(path, 0);
  if (compressed) {
    void *unpacked = target_02002730(*(unsigned *)file >> 8, 0);
    target_02095860(file, unpacked);
    if (file)
      target_0200274c(file);
    file = unpacked;
  }
  Screen *screen = 0;
  target_020885a0(file, &screen);
  switch (screen->format) {
  case 0:
    map->format = 0;
    break;
  case 1:
    map->format = 1;
    break;
  case 2:
    map->format = 0;
    break;
  }
  if (!map->data)
    target_02008cb4(map, screen->width / 8, screen->height / 8);
  target_02008f1c(map, dest, screen->tiles, 0, screen->bytes);
  if (file)
    target_0200274c(file);
}
