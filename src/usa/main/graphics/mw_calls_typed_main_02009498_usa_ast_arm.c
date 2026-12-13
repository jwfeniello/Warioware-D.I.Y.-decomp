/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadTilemapCells main_02009498_usa_ast
#define gDmaQueue target_020c88a4
#define FlushAndDmaCopy target_02002b00_a2317996156
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;

extern int gDmaQueue;

/* Copies the map's cells to `screen` (a BG screen base,
 * GetBackgroundMapAddress) by DMA when the map's `visible` flag is set and
 * both addresses are nonzero. */
void UploadTilemapCells(Tilemap *map, int screen)
{
  extern void FlushAndDmaCopy(int *queue, int source, int destination, int size, int flush);
  int flush;
  u16 size;
  unsigned int cells;
  if (map->visible != 0)
  {
    size = map->size;
    cells = (unsigned int) map->cells;
    if ((cells != 0) && (screen != 0))
    {
      flush = DMA_FLUSH;
      FlushAndDmaCopy(&gDmaQueue, (int) cells, screen, size, flush);
    }
  }
}
