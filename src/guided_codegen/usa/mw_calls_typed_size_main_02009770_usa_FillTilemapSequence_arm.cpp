/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapSequence main_02009770_usa_FillTilemapSequence
#define GetTilemapCellAddress target_020099ec
#define GetTilemapCell target_0200967c
#define SetTilemapCell target_020094f0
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

extern "C" void FillTilemapSequence(Tilemap *map, unsigned x,
                                                      unsigned y, u16 tile,
                                                      unsigned width,
                                                      unsigned height) {
  int mode = map->format == 1 ? 1 : 2;
  if (mode != 1 && mode != 2)
    return;
  for (unsigned j = 0; j < height; j++) {
    u16 *p = GetTilemapCellAddress(map, x, y + j);
    for (unsigned i = 0; i < width; i++)
      *p++ = tile++;
  }
}
