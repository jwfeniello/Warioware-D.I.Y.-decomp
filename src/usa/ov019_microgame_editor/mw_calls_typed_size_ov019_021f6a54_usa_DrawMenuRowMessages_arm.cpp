/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectRuleList ov019_021f6a54_usa_DrawMenuRowMessages
#define HandleTextColorTag target_0200b9d8
#define IsNewRuleLocked target_022063dc
#define DrawActionDescription target_021f4abc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define DrawConditionDescription target_021f3fd4
#define DrawCenteredTaggedText target_0200bea0
#define ConstructImageBuffer target_01ff81c4
#define InitTextStringBuffer target_0200c034
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define CopyCanvasToVram target_01ff8724
#define FreeTextStringBuffer target_0200c05c
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "generated/overlay19_label_canvas.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gSaveManagerHigh[];
void HandleTextColorTag(unsigned short, TagCallbackInfo *);
/* Passed as (TagCallback): the port build widens the unsigned short
 * parameter of the declaration, which no longer converts implicitly. */
/* Returns 1 when editing is locked, despite the name (docs/microgame_editor.md). */
int IsNewRuleLocked(MicrogameEditor *);
int DrawActionDescription(MicrogameEditor *, int, u8 *, int, TextCanvas *, LabelSurface *, int,
                    int, int, const char *);
/* Probably draws the conditions of a rule; returns 0 when it drew none. */
int DrawConditionDescription(MicrogameEditor *, int, u8 *, TextCanvas *, LabelSurface *, int, int,
                    int, const char *, const char *);
}
/* The game being edited; addressed from 021cad24 like the retail code. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
#define RULES_PER_OBJECT 6
#define ROW_HEIGHT 20
#define ROW_CENTER_X 122
/* Main-screen BG 3 (wwdiy/canvas.h flags), at tile byte 32. */
#define ROWS_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)

/* Draws one line per rule of the selected object into a 28 x 20 tile
 * canvas, 20 pixels apart and centred on x 122: rule 0 (the start
 * settings) through DrawActionDescription on its actions, the others
 * through 021f3fd4 on the rule. When a rule draws nothing, shows message
 * 0x1401a6 if editing is locked or 0x1401aa otherwise. Copies the canvas to
 * main-screen BG 3. */
extern "C" void DrawObjectRuleList(MicrogameEditor *editor) {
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
  for (int i = 0; i < RULES_PER_OBJECT; ++i) {
    /* The rule's SavedRule in the game, built in steps as in the retail
     * code. */
    u8 *data = EDITED_GAME + GAME_RULES;
    data += GAME_RULES_PER_OBJECT * editor->object;
    data += GAME_RULE_SIZE * i;
    const char *text = GetMessageString(gMessageBank, 0x1401a5);
    int y = i * ROW_HEIGHT + 3;
    if (i == 0) {
      if (!DrawActionDescription(editor, 1, (u8 *)((SavedRule *)data)->actions, i, &canvas, &surface, ROW_CENTER_X, y, 1,
                           text)) {
        int id = IsNewRuleLocked(editor) ? 0x1401a6 : 0x1401aa;
        const char *fallbackText = GetMessageString(gMessageBank, id);
        DrawCenteredTaggedText(&canvas, ROW_CENTER_X, y, 2, fallbackText, (TagCallback)HandleTextColorTag, 0);
      }
    } else {
      if (!DrawConditionDescription(editor, 1, data, &canvas, &surface, ROW_CENTER_X, y, 1, text,
                           text)) {
        int id = IsNewRuleLocked(editor) ? 0x1401a6 : 0x1401aa;
        const char *fallbackText = GetMessageString(gMessageBank, id);
        DrawCenteredTaggedText(&canvas, ROW_CENTER_X, y, 2, fallbackText, (TagCallback)HandleTextColorTag, 0);
      }
    }
  }
  CopyCanvasToVram(&surface, ROWS_VRAM, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
