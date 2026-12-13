/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundTrackIcon ov018_021dee6c_usa_CopySoundTrackIcon
#define GetSpriteTileNumber target_0200aa84
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
int GetSpriteTileNumber(u8 *), GetCanvasPixel(u8 *, int, int);
void SetCanvasPixel(u8 *, int, int, int), QueueCanvasToVram(u8 *, int, int);
}

/* Draws the icon of the track's instrument in the shown pattern (for the
 * rhythm track, its kit, after the 48 instrument icons) into the tiles of
 * `widget`: copies the 16x16 icon from the icon sheet into the icon buffer
 * and uploads it. */
extern "C" void CopySoundTrackIcon(MusicInstrumentPicker *picker, MusicWidget *widget) {
  unsigned short tile = GetSpriteTileNumber(widget->image);
  int track = picker->track;
  int index = (u8)picker->song->patterns[picker->pattern].instrument[track];
  if (track == MUSIC_RHYTHM_TRACK)
    index += PICKER_RHYTHM_ICONS;
  int row = index / 16, col = index % 16;
  /* long counters compared as int: plain int counters compile differently. */
  long x, y;
  for (y = 0; (int)y < PICKER_ICON_SIZE; y++) {
    for (x = 0; (int)x < PICKER_ICON_SIZE; x++) {
      int pixel = GetCanvasPixel(picker->images[PICKER_INSTRUMENT_ICONS], x + PICKER_ICON_SIZE * col,
                                 y + PICKER_ICON_SIZE * row);
      SetCanvasPixel(picker->images[PICKER_ICON_BUFFER], x, y, pixel);
    }
  }
  QueueCanvasToVram(picker->images[PICKER_ICON_BUFFER], 24, tile * 128);
}
