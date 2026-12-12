/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundTrackIcon ov018_021dee6c_usa_CopySoundTrackIcon
#define GetSpriteTileNumber target_0200aa84
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetSpriteTileNumber(u8 *), GetCanvasPixel(u8 *, int, int);
void SetCanvasPixel(u8 *, int, int, int), CopyTilesWithDefault(u8 *, int, int);
}

extern "C" void CopySoundTrackIcon(u8 *s, u8 *w) {
  unsigned short tile = GetSpriteTileNumber(w + 0xc8);
  int track = *(int *)(s + 0x8270);
  int index =
      (*(u8 **)(s + 0x8268) + 276 * (*(int *)(s + 0x826c)) + track)[0x111];
  if (track == 4)
    index += 48;
  int row = index / 16, col = index % 16;
  long x, y;
  for (y = 0; (int)y < 16; y++) {
    for (x = 0; (int)x < 16; x++) {
      int pixel = GetCanvasPixel(s + 0x100, x + 16 * col, y + 16 * row);
      SetCanvasPixel(s + 0xd8, x, y, pixel);
    }
  }
  CopyTilesWithDefault(s + 0xd8, 24, tile * 128);
}
