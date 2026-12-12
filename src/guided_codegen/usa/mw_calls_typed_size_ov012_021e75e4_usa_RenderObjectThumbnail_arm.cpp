/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderObjectThumbnail ov012_021e75e4_usa_RenderObjectThumbnail
#define GetTiledPixel4bpp target_0202ccb8
#define SetCanvasPixel target_01ff89bc
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define FillBufferRange target_01ff8398
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int IsObjectSlotUsed(u8 *, int), GetObjectAnimationByte(u8 *, int),
    GetTiledPixel4bpp(u8 *, int, int, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
void FillBufferRange(u8 *, int), SetCanvasPixel(u8 *, int, int, int);
}

extern "C" void RenderObjectThumbnail(void *, u8 *save,
                                                         u8 *image, int slot,
                                                         int frame) {
  if (!IsObjectSlotUsed(save, slot) || !image)
    return;
  u8 *pixels = GetObjectFrameTiles_02031498(save, slot, frame, 0);
  if (!pixels)
    return;
  FillBufferRange(image, 0);
  int size = GetObjectAnimationByte(save, slot);
  int tiles = (size + 1) * 2;
  switch (size) {
  case 0: {
    int offset = (32 - tiles * 8) / 2;
    for (int y = 0; y < 16; y++)
      for (int x = 0; x < 16; x++) {
        SetCanvasPixel(image, x + offset, y + offset,
                        GetTiledPixel4bpp(pixels, x, y, tiles));
      }
    break;
  }
  case 1: {
    int offset = (32 - tiles * 8) / 2;
    for (int y = 0; y < 32; y++)
      for (int x = 0; x < 32; x++) {
        SetCanvasPixel(image, x + offset, y + offset,
                        GetTiledPixel4bpp(pixels, x, y, tiles));
      }
    break;
  }
  case 2:
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 0, y * 3 + 0, tiles);
          SetCanvasPixel(image, x * 2 + 0, y * 2 + 0, pixel);
        }
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 1, y * 3 + 0, tiles);
          SetCanvasPixel(image, x * 2 + 1, y * 2 + 0, pixel);
        }
      }
      for (int x = 0; x < 16; x++) {
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 0, y * 3 + 1, tiles);
          SetCanvasPixel(image, x * 2 + 0, y * 2 + 1, pixel);
        }
        {
          int pixel = GetTiledPixel4bpp(pixels, x * 3 + 1, y * 3 + 1, tiles);
          SetCanvasPixel(image, x * 2 + 1, y * 2 + 1, pixel);
        }
      }
    }
    break;
  case 3: {
    unsigned x, y;
    y = 0;
    do {
      x = 0;
      do {
        int pixel = GetTiledPixel4bpp(pixels, x * 2, y * 2, tiles);
        SetCanvasPixel(image, x, y, pixel);
        x++;
      } while ((int)x < 32);
      y++;
    } while ((int)y < 32);
    break;
  }
  }
}
