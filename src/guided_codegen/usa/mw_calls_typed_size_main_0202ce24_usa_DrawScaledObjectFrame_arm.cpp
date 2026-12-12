/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScaledObjectFrame main_0202ce24_usa_DrawScaledObjectFrame
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
#define GetTiledPixel4bpp target_0202ccb8
#define GetObjectFrameTiles_02031498 target_02031498
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
typedef unsigned char u8;
struct Canvas {
  u8 pad[24];
  int x, unused, y;
};
extern "C" {
int IsObjectSlotUsed(u8 *, int), GetObjectAnimationByte(u8 *, int),
    GetTiledPixel4bpp(u8 *, int, int, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
void SetCanvasPixel(Canvas *, int, int, int);
}

extern "C" void DrawScaledObjectFrame(u8 *game, Canvas *dst,
                                                        int obj, int anim,
                                                        int frame, int left,
                                                        int top, int width,
                                                        int height, int scale) {
  if (!IsObjectSlotUsed(game, obj) || !scale)
    return;
  u8 *pixels = GetObjectFrameTiles_02031498(game, obj, anim, frame);
  if (!pixels)
    return;
  int size = GetObjectAnimationByte(game, obj);
  int x = dst->x, y = dst->y;
  int w = width / scale, h = height / scale;
  int row = 0;
  int stride = ((size + 1) * 16) / 8;
  for (; row < h; row++)
    for (int col = 0; col < w; col++) {
      int pixel = GetTiledPixel4bpp(pixels, left + col * scale, top + row * scale,
                                  stride);
      SetCanvasPixel(dst, x + col, y + row, pixel);
    }
}
