/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePlayButtonIcon ov017_021f388c_usa_UpdateGraphicsToolFrame
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define IsGraphicsEditLocked target_021f5f7c
#define GetObjectArtRate target_020310a4
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define UpdatePlayButtonIcon_data_021ff914 target_021ff914
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
/* 021cb850: the microgame being edited (GraphicsAppState.game). */
extern struct GameRef {
  u8 *game;
} gSaveWriteRecord;
int GetObjectArtFrameCount(u8 *, int, int);
/* Icons of the play button: [state][speed], state 0 playing, 1 playing
 * and pressed, 2 stopped. */
extern short UpdatePlayButtonIcon_data_021ff914[][5];
int IsGraphicsEditLocked(GraphicsEditor *), GetObjectArtRate(u8 *, int, int);
void SetSpriteAnimationIndex(u8 *, short);
}

#define PLAY_ICON_STOPPED 2

/* Sets the icon of the frame panel's play button from animationPlaying
 * (forced off for a one-frame animation, shown off while
 * IsGraphicsEditLocked refuses), `pressed` and the animation speed
 * (GetObjectArtRate). */
extern "C" void UpdatePlayButtonIcon(GraphicsEditor *editor,
                                                           int pressed) {
  GameRef *ctx = &gSaveWriteRecord;
  if (GetObjectArtFrameCount(ctx->game, gGraphicsEditObject, gGraphicsEditAnimation) <= 1)
    editor->animationPlaying = 0;
  int playing = editor->animationPlaying;
  if (IsGraphicsEditLocked(editor))
    playing = 0;
  int speed = GetObjectArtRate(ctx->game, gGraphicsEditObject, gGraphicsEditAnimation);
  int state = playing ? !pressed : PLAY_ICON_STOPPED;
  SetSpriteAnimationIndex(editor->frameWidgets[FRAME_PLAY_BUTTON].image, UpdatePlayButtonIcon_data_021ff914[state][speed]);
}
