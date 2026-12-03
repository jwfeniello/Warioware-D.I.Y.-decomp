typedef unsigned char u8;
struct Widget {
  u8 pad[200], image[156];
  unsigned short low : 12, palette : 4;
  u8 unused[6];
  short layer;
  u8 tail[2];
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64;
void target_01ff81c4(void *), target_01ff81fc(void *),
    target_01ff82f0(void *, int, int), target_01ff8398(void *, int),
    target_0202cce8(u8 *, void *, int, int), target_01ff8724(void *, int, int);
int target_02030964(u8 *, int), target_02030f50(u8 *, int),
    target_0200aa84(void *);
}
extern "C" {
void target_02035d60(u8 *, int), target_01ff8bc4(u8 *, u8 *),
    target_01ff8cd0(u8 *, int, int, u8 *, int, int),
    target_020087c8(int, u8 *, int, int, int);
int target_02031458(u8 *, int, int);
u8 target_02030fec(u8 *, int);
u8 *target_02031498(u8 *, int, int, int);
}
extern "C" u8 *target_021cb850;

struct Canvas {
  int width;
  u8 *pixels;
  int bytes;
  u8 rest[28];
};

extern "C" void ov017_021fdd2c_usa_RenderResizedAnimationFrames(u8 *scene,
                                                                int size, int x,
                                                                int y) {
  int count, tile;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int extent;
  int i;
  count = target_02031458(*owner, *(int *)(scene + 0xfbd4),
                          *(int *)(scene + 0xfbd0));
  for (i = 0; i < count; i++) {
    tile =
        (unsigned short)target_0200aa84(((Widget *)(scene + 0xb3e8))[i].image);
    u8 *buf = (u8 *)&((Canvas *)(scene + 0x2500))[i];
    target_02035d60(buf, size);
    u8 srcSize = target_02030fec(*owner, *(int *)(scene + 0xfbd4));
    if (size == srcSize) {
      target_01ff8bc4(buf, target_02031498(*owner, *(int *)(scene + 0xfbd4),
                                           *(int *)(scene + 0xfbd0), i));
    } else {
      extent = (srcSize + 1) * 2;
      target_01ff8cd0(buf, x, y,
                      target_02031498(*owner, *(int *)(scene + 0xfbd4),
                                      *(int *)(scene + 0xfbd0), i),
                      extent, extent);
    }
    int tileOffset = tile << 7;
    target_020087c8(40, *(u8 **)(scene + i * 40 + 0x2504), tileOffset,
                    *(int *)(scene + i * 40 + 0x2508), 0);
  }
}
