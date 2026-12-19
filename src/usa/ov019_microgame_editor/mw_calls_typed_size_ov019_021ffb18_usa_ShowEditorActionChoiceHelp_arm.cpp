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
  case EDITOR_START_PLACE_KIND:
    DrawSceneMessage_021f884c(editor, 0x1500D4 + editor->pickedValue, lower);
    break;
  case EDITOR_START_POINT_OR_AREA:
    DrawSceneMessage_021f884c(editor, 0x1500D0 + editor->pickedValue, lower);
    break;
  case EDITOR_START_OVERLAP:
    DrawSceneMessage_021f884c(editor, 0x1500D2 + editor->pickedValue, lower);
    break;
  case EDITOR_TAP_TARGET:
    DrawSceneMessage_021f884c(editor, 0x1500C8 + editor->pickedValue, lower);
    break;
  case EDITOR_TIME_KIND:
    DrawSceneMessage_021f884c(editor, 0x1500C6 + editor->pickedValue, lower);
    break;
  case EDITOR_CONTACT_KIND:
    DrawSceneMessage_021f884c(editor, 0x1500B8 + editor->pickedValue, lower);
    break;
  case EDITOR_TOUCH_SHAPE:
    DrawSceneMessage_021f884c(editor, 0x1500B4 + editor->pickedValue, lower);
    break;
  case EDITOR_OVERLAP_SHAPE:
    DrawSceneMessage_021f884c(editor, 0x1500B6 + editor->pickedValue, lower);
    break;
  case EDITOR_SWITCH_TEST:
    DrawSceneMessage_021f884c(editor, 0x1500C0 + editor->pickedValue, lower);
    break;
  case EDITOR_ART_TEST:
    DrawSceneMessage_021f884c(editor, 0x1500B2 + editor->pickedValue, lower);
    break;
  case EDITOR_GO_START_KIND:
    DrawSceneMessage_021f884c(editor, 0x150052 + editor->pickedValue, lower);
    break;
  case EDITOR_GO_START_POINT_OR_OBJECT:
    DrawSceneMessage_021f884c(editor, 0x150050 + editor->pickedValue, lower);
    break;
  case EDITOR_GO_DIRECTION_KIND:
    DrawSceneMessage_021f884c(editor, 0x15004D + editor->pickedValue, lower);
    break;
  case EDITOR_JUMP_KIND:
    DrawSceneMessage_021f884c(editor, 0x15004B + editor->pickedValue, lower);
    break;
  case EDITOR_JUMP_POINT_OR_AREA:
    DrawSceneMessage_021f884c(editor, 0x150047 + editor->pickedValue, lower);
    break;
  case EDITOR_JUMP_OVERLAP:
    DrawSceneMessage_021f884c(editor, 0x150049 + editor->pickedValue, lower);
    break;
  case EDITOR_ROAM_OVERLAP:
    DrawSceneMessage_021f884c(editor, 0x15005A + editor->pickedValue, lower);
    break;
  case EDITOR_SWITCH_ACTION:
    DrawSceneMessage_021f884c(editor, 0x1500AA + editor->pickedValue, lower);
    break;
  case EDITOR_ART_ACTION:
    DrawSceneMessage_021f884c(editor, 0x15003F + editor->pickedValue, lower);
    break;
  case EDITOR_WIN_SWITCH_TEST:
    DrawSceneMessage_021f884c(editor, 0x1500D6 + editor->pickedValue, lower);
    break;
  }
  FillTilemapSequence(target_021a0b0c, HELP_X, lower ? 17 : 15, HELP_TILES, HELP_WIDTH, HELP_HEIGHT);
}
