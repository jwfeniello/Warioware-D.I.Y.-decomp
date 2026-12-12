/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScreenTilemap main_02009380_usa_LoadScreenTilemap
#define FreeHeapLocked target_0200274c
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define RegisterGraphicsResourceData target_02095860
#define GetNscrScreenData target_020885a0
#define AllocTilemapBuffer target_02008cb4
#define CopyGraphicsDataToVram target_02008f1c
/* NAMES END */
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
void *LoadFile(const char *, int), *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), RegisterGraphicsResourceData(void *, void *),
    GetNscrScreenData(void *, Screen **), AllocTilemapBuffer(Tilemap *, u16, u16),
    CopyGraphicsDataToVram(Tilemap *, int, void *, int, unsigned);
}

extern "C" void LoadScreenTilemap(Tilemap *map,
                                                    const char *path, int dest,
                                                    int compressed) {
  void *file = LoadFile(path, 0);
  if (compressed) {
    void *unpacked = AllocWithFlags(*(unsigned *)file >> 8, 0);
    RegisterGraphicsResourceData(file, unpacked);
    if (file)
      FreeHeapLocked(file);
    file = unpacked;
  }
  Screen *screen = 0;
  GetNscrScreenData(file, &screen);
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
    AllocTilemapBuffer(map, screen->width / 8, screen->height / 8);
  CopyGraphicsDataToVram(map, dest, screen->tiles, 0, screen->bytes);
  if (file)
    FreeHeapLocked(file);
}
