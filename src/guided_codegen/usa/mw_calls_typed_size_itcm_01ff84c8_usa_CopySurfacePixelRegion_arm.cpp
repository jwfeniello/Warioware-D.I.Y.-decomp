/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySurfacePixelRegion itcm_01ff84c8_usa_CopySurfacePixelRegion
#define GetCanvasPixel target_01ff8a38
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
u8 GetCanvasPixel(u8 *, int, int);
void SetCanvasPixel(u8 *, int, int, u8);
}

extern "C" void CopySurfacePixelRegion(u8 *dest, int x, int y,
                                                         unsigned width,
                                                         unsigned height,
                                                         u8 *source, int sx,
                                                         int sy) {
  for (int row = 0; row < height; ++row)
    for (int col = 0; col < width; ++col)
      SetCanvasPixel(dest, x + col, y + row,
                      (u8)GetCanvasPixel(source, sx + col, sy + row));
}
