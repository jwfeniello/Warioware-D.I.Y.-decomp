/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorFrameButtons ov019_022042d4_usa_ast
#define SetEntryAnimation target_02011960
#define GetObjectArtFrameCount target_02031458
#define gSaveManagerHigh target_021cad24
#define GetSpriteTileNumber target_0200aa84
#define FillCanvas target_01ff8398
#define QueueCanvasToVram target_01ff87cc
#define SetControlVisibility target_0200ea20
/* NAMES END */
/* WarioWare D.I.Y., ARM946E-S. */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern s32 gSaveManagerHigh;
s32 GetSpriteTileNumber(void *image);
s32 GetObjectArtFrameCount(s32 game, s32 object, s32 art);
void FillCanvas(CanvasSurface *, s32 colour);
void QueueCanvasToVram(CanvasSurface *, s32 target, s32 offset);
void SetControlVisibility(EditorControl *, s32 visible);
void SetEntryAnimation(EditorControl *, s32, s32 animation);

/* The edited game, read from data_021cad24 + 0xB2C as the retail
 * relocation does (the same word as CurrentGame, 021cb850). */
#define EDITED_GAME (*((s32 *) (((u8 *) (&gSaveManagerHigh)) + 0xB2C)))
#define FRAME_BUTTONS 4
#define FRAME_UNUSED_ANIMATION 8

/* Clears images2848[2] (colour 1) and copies it into the sprite tiles of
 * objectInfoControls[10] (sub OBJ); clears panelFE28's time; shows the
 * marker controlsFF00[5] with animation `marker`; gives the four frame
 * buttons controlsFF00[6]-[9] animation 0 for the frames the chosen art
 * has (GetObjectArtFrameCount is its frame count) and 8 for the others;
 * shows artSpeed on controlsFF00[10]. */
void RefreshEditorFrameButtons(MicrogameEditor *editor, s32 marker)
{
  s32 frameCount;
  s32 animation;
  s32 frame;
  FillCanvas((CanvasSurface *) editor->images2848[2], 1);
  QueueCanvasToVram((CanvasSurface *) editor->images2848[2], GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                       GetSpriteTileNumber(editor->objectInfoControls[10].image) << 7);
  editor->panelFE28.time = 0;
  SetEntryAnimation(&editor->controlsFF00[5], 0, marker);
  SetControlVisibility(&editor->controlsFF00[5], 1);
  frameCount = GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->chosenArt);
  frame = 0;
  do
  {
    if (frame < frameCount)
    {
      animation = 0;
    }
    else
    {
      animation = FRAME_UNUSED_ANIMATION;
    }
    SetEntryAnimation(&editor->controlsFF00[frame + 6], 0, animation);
    frame += 1;
  }
  while (frame < FRAME_BUTTONS);
  SetEntryAnimation(&editor->controlsFF00[10], 0, editor->artSpeed);
}
