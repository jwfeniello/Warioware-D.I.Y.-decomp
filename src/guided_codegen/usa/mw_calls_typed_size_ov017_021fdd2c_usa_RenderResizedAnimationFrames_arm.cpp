/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderResizedAnimationFrames ov017_021fdd2c_usa_RenderResizedAnimationFrames
#define GetObjectFrameTiles_02031498 target_02031498
#define GetSpriteTileNumber target_0200aa84
#define InitFramePreviewCanvas target_02035d60
#define WritePackedTileRegion target_01ff8bc4
#define BlitTiled4bppToCanvas target_01ff8cd0
#define UploadSpriteTilesToVram target_020087c8
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte target_02030fec
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawObjectSlotIconToCanvas target_0202cce8
#define DrawGlyphWithDefault target_01ff8724
#define IsObjectSlotUsed target_02030964
#define FindObjectSlotIndex target_02030f50
/* NAMES END */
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
void ConstructImageBuffer(void *), DestructImageBuffer(void *),
    InitCanvasSurface(void *, int, int), FillBufferRange(void *, int),
    DrawObjectSlotIconToCanvas(u8 *, void *, int, int), DrawGlyphWithDefault(void *, int, int);
int IsObjectSlotUsed(u8 *, int), FindObjectSlotIndex(u8 *, int),
    GetSpriteTileNumber(void *);
}
extern "C" {
void InitFramePreviewCanvas(u8 *, int), WritePackedTileRegion(u8 *, u8 *),
    BlitTiled4bppToCanvas(u8 *, int, int, u8 *, int, int),
    UploadSpriteTilesToVram(int, u8 *, int, int, int);
int GetObjectAnimationByte16(u8 *, int, int);
u8 GetObjectAnimationByte(u8 *, int);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int);
}
extern "C" u8 *target_021cb850;

struct Canvas {
  int width;
  u8 *pixels;
  int bytes;
  u8 rest[28];
};

extern "C" void RenderResizedAnimationFrames(u8 *scene,
                                                                int size, int x,
                                                                int y) {
  int count, tile;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int extent;
  int i;
  count = GetObjectAnimationByte16(*owner, *(int *)(scene + 0xfbd4),
                          *(int *)(scene + 0xfbd0));
  for (i = 0; i < count; i++) {
    tile =
        (unsigned short)GetSpriteTileNumber(((Widget *)(scene + 0xb3e8))[i].image);
    u8 *buf = (u8 *)&((Canvas *)(scene + 0x2500))[i];
    InitFramePreviewCanvas(buf, size);
    u8 srcSize = GetObjectAnimationByte(*owner, *(int *)(scene + 0xfbd4));
    if (size == srcSize) {
      WritePackedTileRegion(buf, GetObjectFrameTiles_02031498(*owner, *(int *)(scene + 0xfbd4),
                                           *(int *)(scene + 0xfbd0), i));
    } else {
      extent = (srcSize + 1) * 2;
      BlitTiled4bppToCanvas(buf, x, y,
                      GetObjectFrameTiles_02031498(*owner, *(int *)(scene + 0xfbd4),
                                      *(int *)(scene + 0xfbd0), i),
                      extent, extent);
    }
    int tileOffset = tile << 7;
    UploadSpriteTilesToVram(40, *(u8 **)(scene + i * 40 + 0x2504), tileOffset,
                    *(int *)(scene + i * 40 + 0x2508), 0);
  }
}
