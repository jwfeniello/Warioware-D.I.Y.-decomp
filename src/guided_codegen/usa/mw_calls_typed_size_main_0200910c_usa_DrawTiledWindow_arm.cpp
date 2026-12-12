/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTiledWindow main_0200910c_usa_DrawTiledWindow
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

extern "C" void DrawTiledWindow(Tilemap *dst, unsigned x,
                                                  unsigned y, unsigned w,
                                                  unsigned h, Tilemap *src) {
  SetTilemapCell(dst, x, y, GetTilemapCell(src, 0, 0));
  SetTilemapCell(dst, x + w - 1, y, GetTilemapCell(src, src->width - 1, 0));
  SetTilemapCell(dst, x, y + h - 1, GetTilemapCell(src, 0, src->height - 1));
  SetTilemapCell(dst, x + w - 1, y + h - 1,
                  GetTilemapCell(src, src->width - 1, src->height - 1));
  for (unsigned i = 1; i < w - 1; i++) {
    SetTilemapCell(dst, x + i, y,
                    GetTilemapCell(src, 1 + i % (src->width - 2), 0));
    SetTilemapCell(
        dst, x + i, y + h - 1,
        GetTilemapCell(src, 1 + i % (src->width - 2), src->height - 1));
  }
  for (unsigned j = 1; j < h - 1; j++) {
    SetTilemapCell(dst, x, y + j,
                    GetTilemapCell(src, 0, 1 + j % (src->height - 2)));
    SetTilemapCell(
        dst, x + w - 1, y + j,
        GetTilemapCell(src, src->height - 1, 1 + j % (src->height - 2)));
  }
  for (unsigned j = 1; j < h - 1; j++)
    for (unsigned i = 1; i < w - 1; i++) {
      SetTilemapCell(dst, x + i, y + j,
                      GetTilemapCell(src, 1 + i % (src->width - 2),
                                      1 + j % (src->height - 2)));
    }
}
