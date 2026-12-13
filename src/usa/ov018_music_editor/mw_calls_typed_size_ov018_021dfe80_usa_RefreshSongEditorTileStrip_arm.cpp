/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawInstrumentGroupIcons ov018_021dfe80_usa_RefreshSongEditorTileStrip
#define GetSpriteTileNumber target_0200aa84
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define CopyCanvasToVram target_01ff8724
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
int GetSpriteTileNumber(u8 *);
u8 GetCanvasPixel(u8 *, int, int);
void SetCanvasPixel(u8 *, int, int, u8), CopyCanvasToVram(u8 *, int, int);
}

/* Draws the icons of the 8 instruments (or kits) of the shown group into
 * the tiles of the instrument buttons widgets458[10]-[17], one 16x16 icon
 * of the icon sheet at a time through the icon buffer. */
extern "C" void DrawInstrumentGroupIcons(MusicInstrumentPicker *picker) {
  int index = picker->instrument;
  if (picker->track == MUSIC_RHYTHM_TRACK)
    index += PICKER_RHYTHM_ICONS;
  int icon = (index / MUSIC_INSTRUMENT_GROUP) * MUSIC_INSTRUMENT_GROUP;
  int i = 0;
  do {
    /* The image address is added after indexing; widgets458[i + 10].image
     * compiles differently. */
    unsigned short dest = GetSpriteTileNumber((u8 *)&picker->widgets458[i + 10] + 0xC8 /* image */);
    int x, y;
    int column = icon % 16, row = icon / 16;
    y = 0;
    do {
      x = 0;
      do {
        u8 pixel = GetCanvasPixel(picker->images[PICKER_INSTRUMENT_ICONS], x + column * PICKER_ICON_SIZE,
                                  y + row * PICKER_ICON_SIZE);
        SetCanvasPixel(picker->images[PICKER_ICON_BUFFER], x, y, pixel);
        ++x;
      } while (x < PICKER_ICON_SIZE);
      ++y;
    } while (y < PICKER_ICON_SIZE);
    CopyCanvasToVram(picker->images[PICKER_ICON_BUFFER], 24, dest << 7);
    ++i;
    ++icon;
  } while (i < MUSIC_INSTRUMENT_GROUP);
}
