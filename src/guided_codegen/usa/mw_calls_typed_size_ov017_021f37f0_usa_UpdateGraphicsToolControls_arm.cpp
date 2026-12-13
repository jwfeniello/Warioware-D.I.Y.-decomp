/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameAddDeleteButtons ov017_021f37f0_usa_UpdateGraphicsToolControls
#define gGraphicsEditObject target_021a2bcc
#define SetEntryAnimation target_02011960
#define gGraphicsEditAnimation target_021a2c8c
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define MAX_FRAMES 4

extern "C" {
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
/* 021cb850: the microgame being edited (GraphicsAppState.game, declared on
 * its own as the code addresses it directly). */
extern struct GameRef {
  u8 *game;
} gSaveWriteRecord;
int GetObjectArtFrameCount(u8 *, int, int);
int GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *);
void SetEntryAnimation(GraphicsWidget *, int, int);
}

/* Greys out (animation 1, probably) the add frame button when the
 * animation has 4 frames or one more frame does not fit the free object
 * tiles, and the delete frame button for a one-frame animation. */
extern "C" void UpdateFrameAddDeleteButtons(GraphicsEditor *editor) {
  int frameCount;
  int frameTiles;
  int freeTiles;
  u8 *ctx = (u8 *)&gSaveWriteRecord; /* read through a u8 **: ctx->game compiles differently */
  frameCount = GetObjectArtFrameCount(*(u8 **)ctx, gGraphicsEditObject, gGraphicsEditAnimation);
  frameTiles = GetObjectFrameTileCount(*(u8 **)ctx, gGraphicsEditObject);
  freeTiles = GetFreeObjectTileCount(*(u8 **)ctx);
  SetEntryAnimation(&editor->frameWidgets[FRAME_ADD_BUTTON], frameCount == MAX_FRAMES || frameTiles > freeTiles, 0);
  SetEntryAnimation(&editor->frameWidgets[FRAME_DELETE_BUTTON], frameCount == 1, 0);
}
