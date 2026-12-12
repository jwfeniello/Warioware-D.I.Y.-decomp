/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneGridEntryDetails ov010_021dfa3c_usa_ShowSceneGridEntryDetails
#define SetControlVisibility target_0200ea20
#define NNSi_G2dGetTextDirection target_02037360
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define SetSpriteAnimationIndex target_0200aa2c
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define ExpandTextMarkers target_0200c084
#define IsSceneGridEntryEmpty target_021dffc8
#define IsEntryType5Or6 target_021e0018
#define InitTextStringBuffer target_0200c034
#define SetMessageArg target_0200c250
#define FreeTextStringBuffer target_0200c05c
/* NAMES END */
typedef unsigned char u8;
struct Direction {
  signed char x, y;
};
#include "src/guided_codegen/usa/prompt_char_canvas.h"
extern "C" {
extern u8 gMessageBank[], gFont[], target_021a5a00[];
extern const signed char target_021e00b0[];
int IsSceneGridEntryEmpty(u8 *, int), IsEntryType5Or6(u8 *, int),
    GetSpriteTileNumber(u8 *);
u8 *GetMessageString(u8 *, int);
void NNS_G2dCharCanvasInitForOBJ1D(CharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *, int, int),
    NNSi_G2dTextCanvasDrawText(TextCanvas *, int, int, int, int, u8 *, Direction),
    NNSi_G2dTextCanvasDrawString(TextCanvas *, int, int, int, u8 *, u8 **, Direction),
    InitTextStringBuffer(u8 *), SetMessageArg(u8 *, int, u8 *),
    ExpandTextMarkers(u8 *, u8 *), FreeTextStringBuffer(u8 *),
    SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short);
Direction NNSi_G2dGetTextDirection(void *);
}

extern "C" void ShowSceneGridEntryDetails(u8 *s) {
  int locked = 0;
  if (IsSceneGridEntryEmpty(s, (*(int *)(s + 0x27314))))
    locked = 1;
  u8 *title =
      GetMessageString(gMessageBank, (*(int *)(s + 0x27314)) + 0x390001);
  if (locked)
    title = GetMessageString(gMessageBank, 0x390079);
  if (title) {
    CharCanvas ch;
    TextCanvas tx;
    NNS_G2dCharCanvasInitForOBJ1D(&ch, (u8 *)(0x6600000 + (GetSpriteTileNumber(s + 0x5bfc) << 7)),
                    24, 2, 4);
    ch.methods->clear(&ch, 0);
    NNS_G2dTextCanvasInit(&tx, &ch, gFont, 0, 1);
    if (locked)
      NNSi_G2dTextCanvasDrawText(&tx, 0, 4, 2, 0x209, title, NNSi_G2dGetTextDirection(tx.font));
    else
      NNSi_G2dTextCanvasDrawText(&tx, 0, 4, 1, 0x209, title, NNSi_G2dGetTextDirection(tx.font));
    SetControlVisibility(s + 0x5b34, 1);
  } else
    SetControlVisibility(s + 0x5b34, 0);
  u8 msg[76];
  InitTextStringBuffer(msg);
  if (locked)
    ExpandTextMarkers(msg, GetMessageString(gMessageBank,
                                         (*(int *)(s + 0x27314)) + 0x3900f3));
  else {
    int index = (*(int *)(s + 0x27314));
    if (index >= 30 && index <= 35)
      SetMessageArg(msg, 11, target_021a5a00 + (index - 30) * 25);
    ExpandTextMarkers(msg, GetMessageString(gMessageBank,
                                         (*(int *)(s + 0x27314)) + 0x39007a));
  }
  u8 *next = 0;
  if ((*(u8 **)(msg + 4))) {
    CharCanvas ch;
    TextCanvas tx;
    NNS_G2dCharCanvasInitForOBJ1D(&ch, (u8 *)(0x6600000 + (GetSpriteTileNumber(s + 0x5d6c) << 7)),
                    24, 2, 4);
    ch.methods->clear(&ch, 0);
    NNS_G2dTextCanvasInit(&tx, &ch, gFont, 0, 1);
    if (locked) {
      u8 *line = (*(u8 **)(msg + 4));
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, 2, (u8 *)line, &next,
                      NNSi_G2dGetTextDirection(tx.font));
    } else {
      u8 *line = (*(u8 **)(msg + 4));
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, 1, (u8 *)line, &next,
                      NNSi_G2dGetTextDirection(tx.font));
    }
    SetControlVisibility(s + 0x5ca4, 1);
  } else
    SetControlVisibility(s + 0x5ca4, 0);
  if (next) {
    CharCanvas ch;
    TextCanvas tx;
    NNS_G2dCharCanvasInitForOBJ1D(&ch, (u8 *)(0x6600000 + (GetSpriteTileNumber(s + 0x5edc) << 7)),
                    24, 2, 4);
    ch.methods->clear(&ch, 0);
    NNS_G2dTextCanvasInit(&tx, &ch, gFont, 0, 1);
    if (locked) {
      u8 *line = next;
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, 2, (u8 *)line, 0, NNSi_G2dGetTextDirection(tx.font));
    } else {
      u8 *line = next;
      NNSi_G2dTextCanvasDrawString(&tx, 0, 4, 1, (u8 *)line, 0, NNSi_G2dGetTextDirection(tx.font));
    }
    SetControlVisibility(s + 0x5e14, 1);
  } else
    SetControlVisibility(s + 0x5e14, 0);
  FreeTextStringBuffer(msg);
  SetSpriteAnimationIndex(s + 24652, (((*(int *)(s + 0x27314)) + 1) / 100) % 10 + 158);
  SetSpriteAnimationIndex(s + 25020, (((*(int *)(s + 0x27314)) + 1) / 10) % 10 + 158);
  SetSpriteAnimationIndex(s + 25388, (((*(int *)(s + 0x27314)) + 1) / 1) % 10 + 158);
  SetControlVisibility(s + 24452, 1);
  SetControlVisibility(s + 24820, 1);
  SetControlVisibility(s + 25188, 1);
  int index = (*(int *)(s + 0x27314));
  int icon = target_021e00b0[index];
  int show = 0;
  if (IsEntryType5Or6(s, index))
    show = 1;
  if (show && icon >= 0) {
    SetSpriteAnimationIndex(s + 0x649c, icon + 187);
    SetControlVisibility(s + 0x63d4, 1);
  }
}
