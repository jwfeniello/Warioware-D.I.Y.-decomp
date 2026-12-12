/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTilemapRectangle main_0200906c_usa_CopyTilemapRectangle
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

extern "C" void CopyTilemapRectangle(Tilemap *dst, unsigned x,
                                                       unsigned y, unsigned w,
                                                       unsigned h, Tilemap *src,
                                                       unsigned sx,
                                                       unsigned sy) {
  if (w > dst->width - x)
    w = dst->width - x;
  if (h > dst->height - y)
    h = dst->height - y;
  for (unsigned j = 0; j < h; j++)
    for (unsigned i = 0; i < w; i++) {
      unsigned tile = GetTilemapCell(src, sx + i, sy + j);
      SetTilemapCell(dst, i + x, j + y, tile);
    }
}
