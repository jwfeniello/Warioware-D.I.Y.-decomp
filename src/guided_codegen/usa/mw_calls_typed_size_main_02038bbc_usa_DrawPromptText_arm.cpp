/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptText main_02038bbc_usa_DrawPromptText
#define gFont target_021a0a38
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define CopyCanvasToVram target_01ff8724
#define G2_GetBG2CharPtr target_0209127c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define gSceneSteps target_020c1478
#define MeasureMessageGlyph target_0200b7d4
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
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

#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord gSceneSteps[];
extern u8 MeasureMessageGlyph[];
void CopyCanvasToVram(u8 *, int, int);
u8 *G2_GetBG2CharPtr();
void NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

extern "C" void DrawPromptText(u8 *scene, u8 *layer,
                                                 const char *text) {
  CharCanvas characters;
  TextCanvas canvas;
  CopyCanvasToVram(layer, 22, 0x6600);
  NNS_G2dCharCanvasInitForBG(&characters, G2_GetBG2CharPtr() + 0x6600, 32, 3, 4);
  NNS_G2dTextCanvasInit(&canvas, &characters, gFont, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 128, 13, 1, 0x212, text,
                  NNSi_G2dGetTextDirection(canvas.font));
}
