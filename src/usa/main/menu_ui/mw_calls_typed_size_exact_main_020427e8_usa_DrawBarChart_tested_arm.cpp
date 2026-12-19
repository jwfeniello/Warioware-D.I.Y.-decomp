/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawBarChart main_020427e8_usa_DrawBarChart
#define GetRecordBarChartValue target_02042d84
#define _s32_div_f target_020b3f68
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
/* Bar `bar`'s value, the sales of that week: by `source` from the save record (two lookups) or
 * CreationHeader.weeklySales. */
unsigned GetRecordBarChartValue(CreationCase *, int header, int record, int source, int extra, int bar);
unsigned _s32_div_f(unsigned, unsigned);
void QueueCanvasToVram(CanvasSurface *, int, int);
}

/* Draws the second layout's bar chart into image138 (18 x 10 4bpp tiles):
 * CASE_CHART_BARS bars, 7 pixels wide and 12 apart, each as tall as its
 * value (clamped to CASE_CHART_MAX) scaled to CASE_CHART_HEIGHT, drawn up
 * from the bottom. Only the bars up to the one backSprite2AC marks (its
 * id) are drawn, and the marker is moved over that bar's top. Then the
 * image goes to the case's layer. */
extern "C" void DrawBarChart(CreationCase *box, int header, int record, int source, int extra) {
  int left = 3, selected = -1, height = 0;
  MenuSprite *marker = box->backSprite2AC;
  if (marker)
    selected = marker->id;
  for (int i = 0; i < CASE_CHART_BARS && (selected == -1 || i <= selected); i++, left += CASE_CHART_BAR_PITCH) {
    unsigned value = GetRecordBarChartValue(box, header, record, source, extra, i);
    if (!value)
      continue;
    if (value > CASE_CHART_MAX)
      value = CASE_CHART_MAX;
    int h = _s32_div_f(CASE_CHART_HEIGHT * value, CASE_CHART_MAX);
    int top = CASE_CHART_HEIGHT - h;
    int col = left / 8, dx = left - col * 8, row = top / 8;
    /* One row of 8 pixels of the bar in the tile it starts in (aMask) and
     * in the next tile (bMask), 4 bits a pixel, colour 15. */
    unsigned aMask, bMask;
    bMask = aMask = 0;
    int dy = top - row * 8;
    if (i == selected)
      height = h;
    for (int bit = 7; bit >= 0; --bit) {
      aMask = (aMask << 4) + (bit < dx || bit >= dx + 7 ? 0 : 15);
      bMask = (bMask << 4) + (bit + 8 < dx + 7 ? 15 : 0);
    }
    /* Words of tile (col, row); a tile is 8 words, a tile row 18 tiles. */
    unsigned *pair = (unsigned *)box->image138.pixels + (row * CASE_CHART_COLUMNS + col) * 8;
    for (int r = row; r < CASE_CHART_ROWS; r++) {
      unsigned *first = pair + dy;
      unsigned *second = first + 8;
      for (int y = dy; y < 8; y++) {
        *first++ |= aMask;
        *second++ |= bMask;
      }
      pair += CASE_CHART_COLUMNS * 8;
      dy = 0;
    }
  }
  marker = box->backSprite2AC;
  if (marker && selected >= 0 && selected < CASE_CHART_BARS) {
    marker->x = 31 + selected * CASE_CHART_BAR_PITCH;
    marker->y = 109 - height;
  }
  QueueCanvasToVram(&box->image138, box->layer, 0x6000);
}
