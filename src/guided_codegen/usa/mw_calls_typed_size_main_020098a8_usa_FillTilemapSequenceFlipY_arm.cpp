/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapSequenceFlipY main_020098a8_usa_FillTilemapSequenceFlipY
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

extern "C" void FillTilemapSequenceFlipY(Tilemap *map,
                                                           unsigned x,
                                                           unsigned y, u16 tile,
                                                           unsigned width,
                                                           unsigned height) {
  tile |= 0x800;
  int mode = map->format == 1 ? 1 : 2;
  if (mode != 1 && mode != 2)
    return;
  for (int j = height - 1; j >= 0; j--) {
    u16 *p = GetTilemapCellAddress(map, x, y + j);
    for (unsigned i = 0; i < width; i++)
      *p++ = tile++;
  }
}
