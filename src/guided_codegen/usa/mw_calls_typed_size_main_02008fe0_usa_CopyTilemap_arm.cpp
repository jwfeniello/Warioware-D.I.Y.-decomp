/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTilemap main_02008fe0_usa_CopyTilemap
#define GetTilemapCell target_0200967c
#define SetTilemapCell target_020094f0
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
typedef unsigned short u16;
struct Tilemap {
  char pad[10];
  u16 width, height, format;
};
extern "C" {
u16 *GetTilemapCellAddress(Tilemap *, unsigned, unsigned);
unsigned GetTilemapCell(Tilemap *, unsigned, unsigned);
void SetTilemapCell(Tilemap *, unsigned, unsigned, unsigned);
}

extern "C" void CopyTilemap(Tilemap *dst, unsigned x,
                                              unsigned y, Tilemap *src) {
  for (unsigned j = 0; j < src->height; j++) {
    if (j + y >= dst->height)
      break;
    for (unsigned i = 0; i < src->width; i++) {
      if (i + x >= dst->width)
        break;
      unsigned tile = GetTilemapCell(src, i, j);
      SetTilemapCell(dst, i + x, j + y, tile);
    }
  }
}
