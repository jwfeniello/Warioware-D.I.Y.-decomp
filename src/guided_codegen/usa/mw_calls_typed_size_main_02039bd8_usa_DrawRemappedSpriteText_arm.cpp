/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRemappedSpriteText main_02039bd8_usa_DrawRemappedSpriteText
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define CountUtf8Characters target_02001174
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define DestructImageBuffer target_01ff81fc
#define MemCopy32 target_020955c4
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
}

struct SpriteBuffer {
  int state;
  u8 *pixels;
  u8 reserved[32];
};
extern "C" void CountUtf8Characters(const char *), ConstructImageBuffer(SpriteBuffer *),
    InitCanvasSurface(SpriteBuffer *, int, int), DestructImageBuffer(SpriteBuffer *),
    MemCopy32(const u8 *, u8 *, int);
extern "C" u8 target_020b7f0c[];

extern "C" void DrawRemappedSpriteText(
    u8 *sprite, void *font, const char *text, SpriteBuffer *destinationBuffer,
    int color, u8 remap) {
  CharCanvas chars;
  TextCanvas canvas;
  SpriteBuffer buffer;
  CountUtf8Characters(text);
  int tile = GetSpriteTileNumber(sprite + 0xc8);
  unsigned base = ((*(short *)(sprite + 0x16c) & 0x30) == 0x10)
                      ? 0x6400000 + tile * 128
                      : 0x6600000 + tile * 128;
  u8 *dest = (u8 *)base;
  if (destinationBuffer)
    dest = destinationBuffer->pixels;
  ConstructImageBuffer(&buffer);
  InitCanvasSurface(&buffer, 32, 4);
  NNS_G2dCharCanvasInitForOBJ1D(&chars, buffer.pixels, 32, 4, 4);
  chars.methods->clear(&chars, 0);
  NNS_G2dTextCanvasInit(&canvas, &chars, font, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 128, 16, color, 0x212, text,
                  NNSi_G2dGetTextDirection(canvas.font));
  if (remap) {
    u8 *p = buffer.pixels;
    for (int i = 0; i < 4096; i++, p++)
      *p = target_020b7f0c[*p];
  }
  MemCopy32(buffer.pixels, dest, 4096);
  DestructImageBuffer(&buffer);
}
