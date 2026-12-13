/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorActionChoiceHelp ov019_021ffb18_usa_ShowEditorActionChoiceHelp
#define DrawSceneMessage_021f884c target_021f884c
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 target_021a0b0c[];  /* a tile layer (probably main screen) */
/* Draws `message` on images2848[0] (24 x 6 tiles, main BG 3); `lower`
 * probably moves it down for a four-row choice. */
void DrawSceneMessage_021f884c(MicrogameEditor *, int message, int lower),
    FillTilemapSequence(u8 *layer, int x, int y, int firstTile, int width, int height);
}

/* Where the help text box is shown on the layer, in tiles. */
#define HELP_X 4
#define HELP_WIDTH 24
#define HELP_HEIGHT 6
#define HELP_TILES 0xd231

/* Shows the help text of the row picked in a row choice: the state's
 * first help message (0x15003F-0x1500D6) + pickedValue. With four rows
 * the text box is placed at tile row 17, otherwise at 15. */
extern "C" void ShowEditorActionChoiceHelp(MicrogameEditor *editor, int rows) {
  int lower = rows == 4;
  switch (editor->state.current) {
  case 5:
    DrawSceneMessage_021f884c(editor, 0x1500D4 + editor->pickedValue, lower);
    break;
  case 6:
    DrawSceneMessage_021f884c(editor, 0x1500D0 + editor->pickedValue, lower);
    break;
  case 7:
    DrawSceneMessage_021f884c(editor, 0x1500D2 + editor->pickedValue, lower);
    break;
  case 15:
    DrawSceneMessage_021f884c(editor, 0x1500C8 + editor->pickedValue, lower);
    break;
  case 16:
    DrawSceneMessage_021f884c(editor, 0x1500C6 + editor->pickedValue, lower);
    break;
  case 18:
    DrawSceneMessage_021f884c(editor, 0x1500B8 + editor->pickedValue, lower);
    break;
  case 19:
    DrawSceneMessage_021f884c(editor, 0x1500B4 + editor->pickedValue, lower);
    break;
  case 20:
    DrawSceneMessage_021f884c(editor, 0x1500B6 + editor->pickedValue, lower);
    break;
  case 24:
    DrawSceneMessage_021f884c(editor, 0x1500C0 + editor->pickedValue, lower);
    break;
  case 25:
    DrawSceneMessage_021f884c(editor, 0x1500B2 + editor->pickedValue, lower);
    break;
  case 32:
    DrawSceneMessage_021f884c(editor, 0x150052 + editor->pickedValue, lower);
    break;
  case 33:
    DrawSceneMessage_021f884c(editor, 0x150050 + editor->pickedValue, lower);
    break;
  case 37:
    DrawSceneMessage_021f884c(editor, 0x15004D + editor->pickedValue, lower);
    break;
  case 41:
    DrawSceneMessage_021f884c(editor, 0x15004B + editor->pickedValue, lower);
    break;
  case 42:
    DrawSceneMessage_021f884c(editor, 0x150047 + editor->pickedValue, lower);
    break;
  case 43:
    DrawSceneMessage_021f884c(editor, 0x150049 + editor->pickedValue, lower);
    break;
  case 50:
    DrawSceneMessage_021f884c(editor, 0x15005A + editor->pickedValue, lower);
    break;
  case 56:
    DrawSceneMessage_021f884c(editor, 0x1500AA + editor->pickedValue, lower);
    break;
  case 57:
    DrawSceneMessage_021f884c(editor, 0x15003F + editor->pickedValue, lower);
    break;
  case 67:
    DrawSceneMessage_021f884c(editor, 0x1500D6 + editor->pickedValue, lower);
    break;
  }
  FillTilemapSequence(target_021a0b0c, HELP_X, lower ? 17 : 15, HELP_TILES, HELP_WIDTH, HELP_HEIGHT);
}
