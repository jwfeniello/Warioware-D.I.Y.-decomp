/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneText_021f5970 ov005_021f5970_usa_DrawSceneText
#define NNSi_G2dGetTextDirection target_02037360
#define gMessageBank target_021a2760
#define gBgLayers target_021a0ad0
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define QueueCanvasToVram target_01ff87cc
#define GetMessageString target_0200c3cc
#define FindTransferTextLine target_021de820
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define HandleTextColorModeTag target_0200b8a0
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define DrawTextWithRect target_021f7e90
/* NAMES END */
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 gFont[];
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
int GetUtf8SequenceLength(const char *);
int NNSi_G2dFontGetTextWidth(void *, int, const char *);
}

struct TextExtent {
  int width, height;
};
extern "C" {
extern u8 HandleTextColorModeTag[], gMessageBank[], gBgLayers[],
    *target_021a2b90;
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
void NNSi_G2dTextCanvasDrawString(TextCanvas *, int, int, int, const char *, int, Direction);
void QueueCanvasToVram(u8 *, int, int);
const char *GetMessageString(u8 *, int), *FindTransferTextLine(u8 *, int, int);
void DrawTextWithRect(TextExtent *, TextCanvas *, const char *);
}

extern "C" void DrawSceneText_021f5970(u8 *scene) {
  const char *text = GetMessageString(gMessageBank, 0x700ae);
  u8 *state = target_021a2b90;
  if (*(int *)(state + 0x1738)) {
    int index = *(int *)(state + 0xf94);
    text = FindTransferTextLine(state + 0x189c + index * 221, 221, 2);
  }
  (*(CanvasMethods **)(scene + 0x28cb4))
      ->clear((CharCanvas *)(scene + 0x28ca0), 2);

  if (text)
    NNSi_G2dTextCanvasDrawString((TextCanvas *)(scene + 0x28cb8), 0, 3, 1, text, 0,
                    NNSi_G2dGetTextDirection(*(void **)(scene + 0x28cbc)));
  QueueCanvasToVram(scene + 0x28c78, 20, 0x7800);
  gBgLayers[0x10] = 1;
}
