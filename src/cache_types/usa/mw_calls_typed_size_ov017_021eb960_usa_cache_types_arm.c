/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsEditorMainControls ov017_021eb960_usa_cache_types
#define SetControlVisibility target_0200ea20
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditTarget target_021a2c94
#define CopyCanvasLayerBuffer target_02012c1c
#define gScreens target_020c94f4
#define SetupSpriteTileOffset target_02016860
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define RefreshGraphicsEditorState target_021eca68
#define DrawEditedAnimationName target_021f29d0
#define PlaceColorMark target_021f35e0
#define PlaceStampMark target_021f3650
#define PlaceGlyphMark target_021f36b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *);
extern GraphicsCallback gNoCallback; /* the empty callback */
/* The screen settings (ScreenSettings in wwdiy/microgame_play.h): [0] the
 * main and [1] the sub screen, 0x128 bytes each; +0x10 is a screen's
 * visible layers (DISPCNT bits 8-12). Written through byte offsets:
 * indexing it as an s32 array compiles differently. */
extern s32 gScreens;
#define SCREEN_SETTINGS_SIZE 0x128
#define SCREEN_LAYERS 0x10
extern s32 gGraphicsEditFrame;     /* frame being edited */
extern s32 gGraphicsEditTarget;     /* enum GraphicsEditTarget */
void SetControlVisibility(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, s32);
void SetupSpriteTileOffset(GraphicsTileLayer *);
void RefreshGraphicsEditorState(GraphicsEditor *);
void DrawEditedAnimationName(GraphicsEditor *);
void PlaceColorMark(GraphicsEditor *);
void PlaceStampMark(GraphicsEditor *);
void PlaceGlyphMark(GraphicsEditor *);

/* Shows the paint screen's controls again when the frame picker closes
 * (entry 34 of the callback table, and called by 021eb940): the tool,
 * option, colour and page
 * groups, the tool cursor of the current tool, the main buttons, the frame
 * panel, the object widgets (toolCursors[0] for objects, [1] for object
 * parts), playerList for a whole object, the tool panel toolPanel[0]-[5]
 * and [6] for stamps 3+ tiles wide. Hides the frame picker lists and the
 * control at 0xC84, draws the animation name, copies the current frame to
 * both engines' canvases and refreshes all tile layers, starts the grid
 * control animation with no end callback and refreshes the editor
 * state. */
void ShowGraphicsEditorMainControls(GraphicsEditor *editor)
{
  s16 tool;
  s32 object;
  s32 objectPart;
  s32 wholeObject;
  s32 wideStamp;
  s32 frame;
  SetControlVisibility(&editor->toolGroup, 1);
  SetControlVisibility(&editor->shapeGroup, 1);
  SetControlVisibility(&editor->stampCategoryGroup, 1);
  SetControlVisibility(&editor->textOptionGroup, 1);
  SetControlVisibility(&editor->selectionOptionGroup, 1);
  SetControlVisibility(&editor->tool9OptionGroup, 1);
  SetControlVisibility(&editor->colorGroup, 1);
  SetControlVisibility(&editor->colorMark, 1);
  SetControlVisibility(&editor->pageItemGroup, 1);
  tool = editor->toolGroup.selected;
  switch (tool)
  {
    case GRAPHICS_TOOL_STAMP:
      PlaceStampMark(editor);
      break;

    case GRAPHICS_TOOL_TEXT:
      PlaceGlyphMark(editor);
      break;

    default:
      PlaceColorMark(editor);
      break;

  }

  SetControlVisibility(&editor->buttonList, 1);
  SetControlVisibility(&editor->frameList, 1);
  object = 1;
  if ((gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT) && (gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT_PART))
  {
    object = 0;
  }
  SetControlVisibility(&editor->toolCursors[0], object);
  if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT_PART)
  {
    objectPart = 1;
  }
  else
  {
    objectPart = 0;
  }
  SetControlVisibility(&editor->toolCursors[1], objectPart);
  if ((editor->subEdit == 0) && (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT))
  {
    wholeObject = 1;
  }
  else
  {
    wholeObject = 0;
  }
  SetControlVisibility(&editor->playerList, wholeObject);
  SetControlVisibility(&editor->toolPanel[0], 1);
  SetControlVisibility(&editor->toolPanel[1], 1);
  SetControlVisibility(&editor->toolPanel[2], 1);
  SetControlVisibility(&editor->toolPanel[3], 1);
  SetControlVisibility(&editor->toolPanel[4], 1);
  SetControlVisibility(&editor->toolPanel[5], 1);
  if ((editor->toolGroup.selected == GRAPHICS_TOOL_STAMP) && (((u32) editor->stampImage.widthTiles) >= 3U))
  {
    wideStamp = 1;
  }
  else
  {
    wideStamp = 0;
  }
  SetControlVisibility(&editor->toolPanel[6], wideStamp);
  SetControlVisibility(&editor->pickerList, 0);
  SetControlVisibility(&editor->pickerAnimationPanel, 0);
  SetControlVisibility(&editor->pickerFramePanel, 0);
  SetControlVisibility(editor->controlC84, 0);
  DrawEditedAnimationName(editor);
  *((s32 *) (((u8 *) (&gScreens)) + SCREEN_LAYERS)) = 0x1B;                        /* BG0, BG1, BG3, OBJ */
  *((s32 *) (((u8 *) (&gScreens)) + SCREEN_SETTINGS_SIZE + SCREEN_LAYERS)) = 0x1F; /* BG0-BG3, OBJ */
  CopyCanvasLayerBuffer(&editor->mainCanvas[gGraphicsEditFrame], &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
  CopyCanvasLayerBuffer(&editor->subCanvas[gGraphicsEditFrame], &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
  SetupSpriteTileOffset(&editor->mainLayers[gGraphicsEditFrame]);
  frame = 0;
  do
  {
    SetupSpriteTileOffset(&editor->subLayers[frame]);
    frame += 1;
  }
  while (frame < GRAPHICS_CANVAS_FRAMES);
  ShowControlWithParams(editor->gridControl, 1, 0x10, 1, 1);
  editor->gridControlCallback = gNoCallback;
  RefreshGraphicsEditorState(editor);
}
