/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWinConditionGroupList ov019_021f7188_usa_DrawMenuRowMessages
#define IsWinConditionsLocked target_02206698
#define DrawWinConditionGroupText target_021f668c
#define gSaveManagerHigh target_021cad24
#define ProcessScriptOperandWidth target_0200b9d8
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConstructImageBuffer target_01ff81c4
#define InitTextStringBuffer target_0200c034
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawCenteredTaggedText target_0200bea0
#define CopyCanvasToVram target_01ff8724
#define FreeTextStringBuffer target_0200c05c
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "src/guided_codegen/usa/overlay19_label_canvas.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
void ProcessScriptOperandWidth(unsigned short, TagCallbackInfo *);
/* Passed as (TagCallback): the port build widens the unsigned short
 * parameter of the declaration, which no longer converts implicitly. */
int IsWinConditionsLocked(MicrogameEditor *);
int DrawWinConditionGroupText(MicrogameEditor *, int, u8 *, TextCanvas *, int, int, int, const char *,
                    const char *);
}
/* The game being edited; addressed from 021cad24 like the retail code. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define WIN_GROUPS 6
#define ROW_HEIGHT 20
#define ROW_CENTER_X 140
/* Main-screen BG 3 (wwdiy/canvas.h flags), at tile byte 32. */
#define ROWS_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)

/* Draws one line per win-condition group into a 28 x 20 tile canvas, 20
 * pixels apart and centred on x 140, with DrawWinConditionGroupText on the
 * group. When a group draws nothing, shows message 0x1401a6 if
 * IsWinConditionsLocked returns nonzero and 0x1401aa otherwise (the pair
 * DrawMenuRowMessages_021f6a54 shows for rules). Copies the canvas to
 * main-screen BG 3. */
extern "C" void DrawWinConditionGroupList(MicrogameEditor *editor) {
  LabelMessage message;
  LabelSurface surface;
  CharCanvas chars;
  TextCanvas canvas;
  ConstructImageBuffer(&surface);
  InitTextStringBuffer(&message);
  InitCanvasSurface(&surface, 28, 20);
  FillCanvas(&surface, 0);
  NNS_G2dCharCanvasInitForBG(&chars, surface.pixels, 28, 20, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, target_021a0a50, 0, 6);
  for (int i = 0; i < WIN_GROUPS; ++i) {
    SavedRules *rules = (SavedRules *)(EDITED_GAME + GAME_RULES);

    const char *text = GetMessageString(gMessageBank, 0x1401a5);
    int y = i * ROW_HEIGHT + 3;
    if (!DrawWinConditionGroupText(editor, 1, (u8 *)&rules->winConditions[i], &canvas, ROW_CENTER_X, y, 1,
                         text, text)) {
      int id = IsWinConditionsLocked(editor) ? 0x1401a6 : 0x1401aa;
      const char *fallbackText = GetMessageString(gMessageBank, id);
      DrawCenteredTaggedText(&canvas, ROW_CENTER_X, y, 2, fallbackText, (TagCallback)ProcessScriptOperandWidth, 0);
    }
  }
  CopyCanvasToVram(&surface, ROWS_VRAM, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
