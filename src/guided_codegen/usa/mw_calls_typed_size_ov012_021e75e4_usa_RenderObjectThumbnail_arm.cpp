typedef unsigned char u8;
extern "C" {
int target_02030964(u8 *, int), target_02030fec(u8 *, int),
    target_0202ccb8(u8 *, int, int, int);
u8 *target_02031498(u8 *, int, int, int);
void target_01ff8398(u8 *, int), target_01ff89bc(u8 *, int, int, int);
}

extern "C" void ov012_021e75e4_usa_RenderObjectThumbnail(void *, u8 *save,
                                                         u8 *image, int slot,
                                                         int frame) {
  if (!target_02030964(save, slot) || !image)
    return;
  u8 *pixels = target_02031498(save, slot, frame, 0);
  if (!pixels)
    return;
  target_01ff8398(image, 0);
  int size = target_02030fec(save, slot);
  int tiles = (size + 1) * 2;
  switch (size) {
  case 0: {
    int offset = (32 - tiles * 8) / 2;
    for (int y = 0; y < 16; y++)
      for (int x = 0; x < 16; x++) {
        target_01ff89bc(image, x + offset, y + offset,
                        target_0202ccb8(pixels, x, y, tiles));
      }
    break;
  }
  case 1: {
    int offset = (32 - tiles * 8) / 2;
    for (int y = 0; y < 32; y++)
      for (int x = 0; x < 32; x++) {
        target_01ff89bc(image, x + offset, y + offset,
                        target_0202ccb8(pixels, x, y, tiles));
      }
    break;
  }
  case 2:
    for (int y = 0; y < 16; y++) {
      for (int x = 0; x < 16; x++) {
        {
          int pixel = target_0202ccb8(pixels, x * 3 + 0, y * 3 + 0, tiles);
          target_01ff89bc(image, x * 2 + 0, y * 2 + 0, pixel);
        }
        {
          int pixel = target_0202ccb8(pixels, x * 3 + 1, y * 3 + 0, tiles);
          target_01ff89bc(image, x * 2 + 1, y * 2 + 0, pixel);
        }
      }
      for (int x = 0; x < 16; x++) {
        {
          int pixel = target_0202ccb8(pixels, x * 3 + 0, y * 3 + 1, tiles);
          target_01ff89bc(image, x * 2 + 0, y * 2 + 1, pixel);
        }
        {
          int pixel = target_0202ccb8(pixels, x * 3 + 1, y * 3 + 1, tiles);
          target_01ff89bc(image, x * 2 + 1, y * 2 + 1, pixel);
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
        int pixel = target_0202ccb8(pixels, x * 2, y * 2, tiles);
        target_01ff89bc(image, x, y, pixel);
        x++;
      } while ((int)x < 32);
      y++;
    } while ((int)y < 32);
    break;
  }
  }
}
