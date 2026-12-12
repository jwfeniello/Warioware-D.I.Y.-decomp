/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCanvasFrameSprites ov017_021f43ec_usa_lines
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern void SetSpriteAnimationIndex();

/* The edit target global 021a2c94 (enum GraphicsEditTarget), read through
 * its plain address: the code loads it without a relocation. */
#define EDIT_TARGET (*(u32 *)0x21a2c94u)

/* Sets the two canvas frame sprites (toolCursors[0] and [1]): animation
 * 103 at (96, 96) for backgrounds, objects and record slots; for an object
 * part, [0] gets animation 104 at (128, 96). */
void  SetCanvasFrameSprites(GraphicsEditor *editor)
{
  switch ( EDIT_TARGET )
  {
    case GRAPHICS_EDIT_BACKGROUND:
    case GRAPHICS_EDIT_OBJECT:
    case GRAPHICS_EDIT_RECORD_SLOT:
      SetSpriteAnimationIndex(editor->toolCursors[0].image, 103);
      *(u16 *)&editor->toolCursors[0].x = 96;
      *(u16 *)&editor->toolCursors[0].y = 96;
      SetSpriteAnimationIndex(editor->toolCursors[1].image, 103);
      *(u16 *)&editor->toolCursors[1].x = 96;
      *(u16 *)&editor->toolCursors[1].y = 96;
      break;
    case GRAPHICS_EDIT_OBJECT_PART:
      SetSpriteAnimationIndex(editor->toolCursors[0].image, 104);
      *(u16 *)&editor->toolCursors[0].x = 128;
      *(u16 *)&editor->toolCursors[0].y = 96;
      SetSpriteAnimationIndex(editor->toolCursors[1].image, 103);
      *(u16 *)&editor->toolCursors[1].x = 128;
      *(u16 *)&editor->toolCursors[1].y = 96;
      break;
    default:
      break;
  }
}
