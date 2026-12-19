/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScreenTilemap main_02009380_usa_LoadScreenTilemap
#define FreeHeapLocked target_0200274c
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define MI_UncompressLZ8 target_02095860
#define NNS_G2dGetUnpackedScreenData target_020885a0
#define AllocTilemapBuffer target_02008cb4
#define CopyTilemapCells target_02008f1c
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
extern "C" {
void *LoadFile(const char *, int), *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), MI_UncompressLZ8(void *, void *),
    NNS_G2dGetUnpackedScreenData(void *, ScreenFileData **), AllocTilemapBuffer(Tilemap *, u16, u16),
    CopyTilemapCells(Tilemap *, int, void *, int, unsigned);
}

/* Loads an NSCR file (LZ-compressed when `compressed` is set) into `map`
 * at byte `offset` of its cells: takes the cell format from the file,
 * allocates the cells at the file's size if the map has none yet, copies
 * the screen data and frees the file. */
extern "C" void LoadScreenTilemap(Tilemap *map, const char *path, int offset, int compressed) {
  void *file = LoadFile(path, 0);
  if (compressed) {
    /* The LZ header's upper 24 bits are the unpacked size. */
    void *unpacked = AllocWithFlags(*(unsigned *)file >> 8, 0);
    MI_UncompressLZ8(file, unpacked);
    if (file)
      FreeHeapLocked(file);
    file = unpacked;
  }
  ScreenFileData *screen = 0;
  NNS_G2dGetUnpackedScreenData(file, &screen);
  switch (screen->format) {
  case SCREEN_FORMAT_TEXT:
    map->format = TILEMAP_TEXT;
    break;
  case SCREEN_FORMAT_AFFINE:
    map->format = TILEMAP_AFFINE;
    break;
  case SCREEN_FORMAT_AFFINE_EXT:
    map->format = TILEMAP_TEXT;
    break;
  }
  if (!map->cells)
    AllocTilemapBuffer(map, screen->width / CANVAS_TILE, screen->height / CANVAS_TILE);
  CopyTilemapCells(map, offset, screen->cells, 0, screen->size);
  if (file)
    FreeHeapLocked(file);
}
