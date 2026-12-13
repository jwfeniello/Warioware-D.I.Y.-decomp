/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadDrumPreviewTiles ov018_021def24_usa_UploadDrumPreviewTiles
#define SetCanvasPixel target_01ff89bc
#define GetSpriteTileNumber target_0200aa84
#define QueueCanvasToVram target_01ff87cc
#define GetCanvasPixel target_01ff8a38
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
int GetSpriteTileNumber(u8 *);
void SetCanvasPixel(u8 *, int, int, u8), QueueCanvasToVram(u8 *, int, int);
u8 GetCanvasPixel(u8 *, int, int);
}

/* SetCanvasPixel through an inline template taking its arguments by
 * reference; the direct call compiles differently. */
template <class A0, class A1, class A2, class A3>
inline void uploadPreviewTile(const A0 &v0, const A1 &v1, const A2 &v2,
                              const A3 &v3) {
  SetCanvasPixel(v0, v1, v2, v3);
}

/* Redraws the 14 drum icons of the rhythm page for the kit of the shown
 * pattern: for each drum, copies a 16x16 block of the drum icon sheet
 * (column = drum, row = kit) into the drum's image buffer and uploads it
 * to the tiles of widgets3EB0[28 + drum]. */
extern "C" void UploadDrumPreviewTiles(MusicInstrumentPicker *picker) {
  {
    int drum = 0;
    if (drum < MUSIC_DRUM_IDS) {
      do {
        /* The widget and buffer addresses are computed from byte pointers
         * in this order; the plain member forms compile differently. */
        unsigned short tile = GetSpriteTileNumber((u8 *)&picker->widgets3EB0[28 + drum] + 0xC8 /* image */);
        u8 *image = (&picker->images[PICKER_DRUM_PREVIEWS])[drum];
        for (int y = 0; y < PICKER_ICON_SIZE; ++y)
          for (int x = 0; x < PICKER_ICON_SIZE; ++x) {
            u8 *song = (u8 *)picker->song;
            int pattern = picker->pattern;
            /* song->patterns[pattern].drum_kit; the struct form compiles
             * differently. */
            uploadPreviewTile(image, x, y,
                           GetCanvasPixel(picker->images[PICKER_DRUM_ICONS], x + drum * PICKER_ICON_SIZE,
                                          y + song[pattern * MUSIC_PATTERN_SIZE + MUSIC_SONG_PATTERNS_OFFSET
                                                   + MUSIC_PATTERN_KIT_OFFSET] * PICKER_ICON_SIZE));
          }
        QueueCanvasToVram(image, 24, tile << 7);
        ++drum;
      } while (drum < MUSIC_DRUM_IDS);
    }
  }
}
