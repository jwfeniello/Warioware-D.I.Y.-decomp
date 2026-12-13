/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAnimationNameLabel ov017_021fe188_usa_shared_context
#define gGraphicsSelectorObject target_021a2ba4
#define gMessageBank target_021a2760
#define gSaveWriteRecord target_021cb850
#define GetObjectArtName target_02031018
#define GetObjectArtFrameCount target_02031458
#define GetMessageString target_0200c3cc
#define DrawSpriteText_020376c4 target_020376c4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern u8 gMessageBank[];
extern s32 gGraphicsSelectorObject; /* object shown in the animation selector */
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
/* The name and the frame count of animation (object, animation). */
u8 *GetObjectArtName(u8 *, s32, s32);
s32 GetObjectArtFrameCount(u8 *, s32, s32);
u8 *GetMessageString(u8 *, s32);
void DrawSpriteText_020376c4(GraphicsWidget *, u8 *, s32);

#define MESSAGE_NO_ANIMATION 0x24
#define NAME_TEXT_COLOR 0xE

/* Draws the name of the chosen animation of the selector object into
 * framePanelWidgets[1], or message 0x24 when the animation has no frames. */
void DrawAnimationNameLabel(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveWriteRecord;
  u8 *name;

  if (GetObjectArtFrameCount((*game), gGraphicsSelectorObject, menu->animation) != 0) {
    name = GetObjectArtName((*game), gGraphicsSelectorObject, menu->animation);
  } else {
    name = GetMessageString(gMessageBank, MESSAGE_NO_ANIMATION);
  }
  DrawSpriteText_020376c4(&menu->framePanelWidgets[ANIMATION_NAME_LABEL], name, NAME_TEXT_COLOR);
}
