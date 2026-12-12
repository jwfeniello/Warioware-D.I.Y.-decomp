/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawOffsetText main_02041740_usa_DrawOffsetText
#define gFont target_021a0a38
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawOrientedText target_020175e4
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 gFont[], target_020b8034[];
void NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int),
    DrawOrientedText(TextCanvas *, int, int, int, int, const char *),
    QueueCanvasToVram(u8 *, int, int);
}

extern "C" void DrawOffsetText(u8 *scene, const char *text,
                                                 int x, int y, int width,
                                                 int height, u8 fill, int inset,
                                                 int flags) {
  CharCanvas chars;
  TextCanvas canvas;
  NNS_G2dCharCanvasInitForBG(&chars, *(u8 **)(scene + 0xec), width, height, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 1);
  chars.methods->clear(&chars, fill);
  if (text)
    DrawOrientedText(&canvas, x % 8 + inset, y % 8,
                    target_020b8034[*(int *)(scene + 0x1c8)], flags, text);
  QueueCanvasToVram(scene + 0xe8, *(int *)(scene + 0xd8), 0x7800);
}
