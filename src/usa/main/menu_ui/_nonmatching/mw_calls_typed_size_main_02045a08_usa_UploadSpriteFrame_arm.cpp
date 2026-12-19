/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UploadSpriteFrame main_02045a08_usa_UploadSpriteFrame
#define GetSpriteTileNumber target_0200aa84
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetSpriteTileNumber(u8 *);
void UploadSpriteTilesToVram(int, u8 *, int, int, int);
}

/* Shows picture `frame` (mouth open or closed, two faces) of a speaker of
 * the tutorial balloon, 0 left or 1 right: queues its 20 tiles from image128
 * or image150 to the characters of the speaker's sprite in sub OBJ VRAM. */
extern "C" void UploadSpriteFrame(u8 *scene, int side,
                                                    int frame) {
  int tile;
  u8 *pixels;
  if (side == 0) {
    tile = GetSpriteTileNumber(scene + 0x348);
    pixels = *(u8 **)(scene + 0x12c);
  } else {
    tile = GetSpriteTileNumber(scene + 0x4b8);
    pixels = *(u8 **)(scene + 0x154);
  }
  int offset = tile << 7;
  pixels += frame * 640;
  int flags = 0;
  int size = 640;
  UploadSpriteTilesToVram(40, pixels, offset, size, flags);
}