/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadDrumPreviewTiles ov018_021def24_usa_UploadDrumPreviewTiles
#define GetSpriteTileNumber target_0200aa84
#define SetCanvasPixel target_01ff89bc
#define CopyTilesWithDefault target_01ff87cc
#define GetCanvasPixel target_01ff8a38
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
struct Widget {
  u8 data[368];
};
struct Image {
  u8 data[40];
};
extern "C" {
int GetSpriteTileNumber(u8 *);
void SetCanvasPixel(u8 *, int, int, u8), CopyTilesWithDefault(u8 *, int, int);
u8 GetCanvasPixel(u8 *, int, int);
}

template <class A0, class A1, class A2, class A3>
inline void uploadPreviewTile(const A0 &v0, const A1 &v1, const A2 &v2,
                                const A3 &v3) {
  SetCanvasPixel(v0, v1, v2, v3);
}

/* Redraws the 14 drum icons for the drum kit of the current pattern: for
 * each drum, copies a 16x16 block from the canvas at +0x128 (column = drum,
 * row = kit) into a 40-byte image buffer and uploads it to the tiles of
 * sprite 28 + drum. `panel` is the editor's sub-object at +0x234b4 (see
 * PreviewTrackInstrument); it keeps the song and pattern index at +0x8268
 * and +0x826c. */
extern "C" void UploadDrumPreviewTiles(u8 *panel) {
  {
    int drum = 0;
    if (drum < 14) {
      do {
        unsigned short tile =
            GetSpriteTileNumber(((Widget *)(panel + 0x3eb0))[28 + drum].data + 200);
        u8 *image = ((Image *)(panel + 0x150))[drum].data;
        for (int y = 0; y < 16; ++y)
          for (int x = 0; x < 16; ++x) {
            u8 *song = *(u8 **)(panel + 0x8268);
            int pattern = *(int *)(panel + 0x826c);
            /* song->patterns[pattern].drum_kit; the struct form compiles
             * differently. 276 = sizeof(MusicPattern). */
            uploadPreviewTile(
                image, x, y,
                GetCanvasPixel(panel + 0x128, x + drum * 16,
                                y + song[pattern * 276 + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_KIT_OFFSET] * 16));
          }
        CopyTilesWithDefault(image, 24, tile << 7);
        ++drum;
      } while (drum < 14);
    }
  }
}