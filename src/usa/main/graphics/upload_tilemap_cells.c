#include "wwdiy/widget.h"
#include "wwdiy/decls/main_data.h"
typedef unsigned short u16;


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
