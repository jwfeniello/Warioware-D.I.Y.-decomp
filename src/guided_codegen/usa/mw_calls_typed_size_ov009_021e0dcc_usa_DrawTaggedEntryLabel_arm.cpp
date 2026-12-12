/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTaggedEntryLabel ov009_021e0dcc_usa_DrawTaggedEntryLabel
#define InitCanvasSurface target_01ff82f0
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define HandleResourceChunk1AAlt target_0200bd84
#define DrawOrientedTaggedText target_0200bf04
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
struct LabelTagState {
  int state, index;
  u8 remaining[32];
};
extern "C" {
void InitCanvasSurface(u8 *, int, int),
    NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
extern u8 gFont[], gMessageBank[], target_021a58d5[];
const char *GetMessageString(u8 *, int);
void HandleResourceChunk1AAlt(unsigned short, TagCallbackInfo *),
    DrawOrientedTaggedText(TextCanvas *, int, int, int, const char *, TagCallback,
                    void *);
}

extern "C" void DrawTaggedEntryLabel(u8 *scene, int index) {
  CharCanvas chars;
  TextCanvas canvas;
  LabelTagState tag;
  InitCanvasSurface(scene + 0x2568 + index * 40, 20, 2);
  NNS_G2dCharCanvasInitForOBJ1D(&chars, *(u8 **)(scene + index * 40 + 0x256c), 20, 2, 4);
  chars.methods->clear(&chars, 0);
  NNS_G2dTextCanvasInit(&canvas, &chars, gFont, 0, 1);
  const char *text = GetMessageString(gMessageBank, 0x210400 + index);
  DrawOrientedTaggedText(&canvas, 0, 4, 1, text, HandleResourceChunk1AAlt, &tag);
  int value = (short)tag.index;
  if (value < 0)
    value = 0;
  if (value >= 7)
    value = 6;
  ((int *)(scene + 0x3968))[index] = value;
  (scene + index)[0x24e8] = 1;
  if (target_021a58d5[index] == 1)
    (scene + index)[0x3b68] = 1;
  else
    (scene + index)[0x3b68] = 0;
}
