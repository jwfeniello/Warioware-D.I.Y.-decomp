/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptMessage main_0203724c_usa_DrawPromptMessage
#define SetRect_0203734c target_0203734c
#define NNSi_G2dGetTextDirection target_02037360
#define MeasureMessageGlyph target_0200b7d4
#define DrawGlyphWithDefault target_01ff8724
#define DrawTextDefaultFont target_0208b098
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define GetUtf8SequenceLength target_020011ec
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define G2_GetBG2CharPtr target_0209127c
/* NAMES END */
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 target_021a0a38[];
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int);
void SetRect_0203734c(TextCanvas *, CharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
void NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, const char *, Direction);
int GetUtf8SequenceLength(const char *);
int NNSi_G2dFontGetTextWidth(void *, int, const char *);
}

#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_020c1478[];
extern u8 MeasureMessageGlyph[];
void DrawGlyphWithDefault(u8 *, int, int);
u8 *G2_GetBG2CharPtr();
void DrawTextDefaultFont(CharCanvas *, u8 *, int, int, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, u8 *, void *,
                     Direction);
}

extern "C" void DrawPromptMessage(u8 *scene, u8 *control) {
  CharCanvas characters;
  TextCanvas canvas;
  DrawTextDefaultFont(&characters, *(u8 **)(scene + 0x2368), 27, 3, 4);
  SetRect_0203734c(&canvas, &characters, target_021a0a38, 0, 0);
  characters.methods->clear(&characters, 1);
  const char *text = *(const char **)(scene + 0x23d8);
  if (text)
    NNSi_G2dTextCanvasDrawTaggedText(&canvas, 2, 1, 2, text, MeasureMessageGlyph, 0,
                    NNSi_G2dGetTextDirection(canvas.font));
  DrawGlyphWithDefault(scene + 0x2364, 37, 0xe00);
  MemberCallbackRecord next = target_020c1478[36];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(control + 0xa4) = next;
}
