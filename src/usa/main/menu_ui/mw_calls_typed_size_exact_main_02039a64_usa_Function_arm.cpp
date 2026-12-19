/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPatternThumbnail main_02039a64_usa_Function
#define SetCanvasPixel target_01ff89bc
#define CopyCanvasToVram target_01ff8724
#define DrawPatternThumbnail_data_020b7ef8 target_020b7ef8
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
#include "wwdiy/music.h"
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef signed char s8;

extern "C" {
/* The colours of the four melodic tracks' marks. */
extern int DrawPatternThumbnail_data_020b7ef8[MUSIC_MELODIC_TRACKS];
void ConstructImageBuffer(CanvasSurface *);
void DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, int, int);
void FillCanvas(CanvasSurface *, int);
void SetCanvasPixel(CanvasSurface *, int, int, int);
void CopyCanvasToVram(CanvasSurface *, int, int);
int GetSpriteTileNumber(void *);
}

#define THUMB_DRUM_ROW 13              /* the pixel row of the rhythm marks */
#define THUMB_DRUM_COLOR 4
/* VRAM targets: main or sub engine OBJ (canvas.h). */
#define THUMB_MAIN_OBJ (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define THUMB_SUB_OBJ (GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)

/* Draws a 16 x 16 thumbnail of a song pattern into the characters of a
 * sprite image (`image`, a sprite's image at +0xC8): one column per four
 * steps, a mark in row 3 * track + 1 in the track's colour where a
 * melodic track has a note in those steps, and a mark in row 13 where any
 * drum plays. `mainScreen` picks main OBJ VRAM, else sub. Returns 0 only
 * for an empty pattern whose extra[1] (blank pattern) is set. `scene` is
 * not used.
 *
 * The note bytes are read through pointers from the start of the pattern,
 * four at a time; indexing notes[track][step] compiles differently. */
extern "C" int DrawPatternThumbnail(void *scene, u8 *pattern, int image, int mainScreen) {
    CanvasSurface thumb;
    int found = 0;
    ConstructImageBuffer(&thumb);
    InitCanvasSurface(&thumb, 2, 2);
    FillCanvas(&thumb, found);
    for (int step = 0; step < MUSIC_STEPS; step += 4) {
        for (int track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
            s8 *p = (s8 *)pattern + step + track * MUSIC_STEPS; /* notes[track][step] */
            int b0 = p[0];
            int b1 = p[1];
            int b2 = p[2];
            int b3 = p[3];
            if (!(b0 == MUSIC_NO_NOTE && b1 == MUSIC_NO_NOTE && b2 == MUSIC_NO_NOTE &&
                  b3 == MUSIC_NO_NOTE)) {
                SetCanvasPixel(&thumb, step / 2, track * 3 + 1, DrawPatternThumbnail_data_020b7ef8[track]);
                found = 1;
            }
        }
        for (int row = 0; row < MUSIC_DRUM_ROWS; row++) {
            s8 *p = (s8 *)pattern + step + row * MUSIC_STEPS; /* drums[row][step] - 0x80 */
            int b1 = p[MUSIC_PATTERN_DRUMS_OFFSET + 1];
            int b2 = p[MUSIC_PATTERN_DRUMS_OFFSET + 2];
            int b3 = p[MUSIC_PATTERN_DRUMS_OFFSET + 3];
            int b0 = p[MUSIC_PATTERN_DRUMS_OFFSET];
            if (!(b0 == MUSIC_NO_NOTE && b1 == MUSIC_NO_NOTE && b2 == MUSIC_NO_NOTE &&
                  b3 == MUSIC_NO_NOTE)) {
                SetCanvasPixel(&thumb, step / 2, THUMB_DRUM_ROW, THUMB_DRUM_COLOR);
                found = 1;
            }
        }
    }
    int tile = GetSpriteTileNumber((void *)image);
    if (mainScreen)
        CopyCanvasToVram(&thumb, THUMB_MAIN_OBJ, tile * SCENE_OBJ_TILE_BYTES);
    else
        CopyCanvasToVram(&thumb, THUMB_SUB_OBJ, tile * SCENE_OBJ_TILE_BYTES);
    int result;
    if (found || !((u8 *)((MusicPattern *)pattern)->extra)[1]) /* read unsigned */
        result = 1;
    else
        result = 0;
    DestructImageBuffer(&thumb);
    return result;
}
