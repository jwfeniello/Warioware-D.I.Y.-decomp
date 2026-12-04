typedef unsigned char u8;
extern "C" {
int target_0200aa84(u8 *);
void target_020087c8(int, u8 *, int, int, int);
}

struct Frame {
  u8 pixels[640];
};

extern "C" void main_02045a08_usa_UploadSpriteFrame(u8 *scene, int side,
                                                    int frame) {
  int tile;
  u8 *pixels;
  if (side == 0) {
    tile = target_0200aa84(scene + 0x348);
    pixels = *(u8 **)(scene + 0x12c);
  } else {
    tile = target_0200aa84(scene + 0x4b8);
    pixels = *(u8 **)(scene + 0x154);
  }
  int offset = tile << 7;
  pixels += frame * 640;
  int flags = 0;
  int size = 640;
  target_020087c8(40, pixels, offset, size, flags);
}