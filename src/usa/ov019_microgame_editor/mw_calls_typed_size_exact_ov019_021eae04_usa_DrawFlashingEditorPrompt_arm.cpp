/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFlashingEditorPrompt ov019_021eae04_usa_DrawFlashingEditorPrompt
#define gSubBg3 target_021a0b5c
#define CopyTilemapRectangle target_0200906c
#define gScreens target_020c94f4
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define StartEditorExample target_021f9724
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gScreens[];  /* background layer settings */
extern u8 gSubBg3[];  /* a tile layer */
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    LoadEditorPromptTilemap_021f7b18(MicrogameEditor *, int),
    /* probably starts the example animation (021f9724, nonmatching) */
    StartEditorExample(MicrogameEditor *);
}

/* Update step on examplePanel before an example plays: sets the layer
 * setting word at 0x188 to 1, shows tilemaps[3] in the 24 x 16 tile area
 * at (4, 7) of the layer and flashes the top 13 rows between tilemaps[0]
 * and [1] every 4 ticks. Once `panel` has run 20 ticks it loads prompt
 * tilemap 1 and starts the example. */
extern "C" void DrawFlashingEditorPrompt(MicrogameEditor *editor, EditorPanel *panel) {
  int time = editor->examplePanel.time;
  int phase = (time / 4096 >> 2) & 1;
  *(int *)(gScreens + 0x188) = 1;
  CopyTilemapRectangle(gSubBg3, 4, 7, 24, 16, editor->tilemaps[3], 0, 0);
  CopyTilemapRectangle(gSubBg3, 4, 7, 24, 13,
                       phase ? editor->tilemaps[0] : editor->tilemaps[1], 0, 0);
  if (panel->time >= 0x14000) {
    LoadEditorPromptTilemap_021f7b18(editor, 1);
    StartEditorExample(editor);
  }
}
