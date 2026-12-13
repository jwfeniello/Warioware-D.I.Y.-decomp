/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationPlayer ov017_021fcf48_usa_UpdateObjectAnimationFrame
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define GetObjectArtRate target_020310a4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
extern int target_022010b8[]; /* timer units per frame for each animation speed */
/* The frame count and the speed of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int), GetObjectArtRate(u8 *, int, int);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *, short);
}

/* Icons of previewFrameNumbers[i]. */
#define FRAME_NUMBER_ICON 122       /* + i: a frame of the animation */
#define FRAME_NUMBER_SHOWN_ICON 126 /* + i: the frame shown */
#define FRAME_NUMBER_NONE_ICON 130  /* + i: no such frame */
#define PREVIEW_START_DELAY -0x8000 /* previewList.timer before the animation starts */

/* Animation callback of the animation player (table entry 90), with
 * player = previewList: while previewAnimates is set and the start delay
 * (timer -0x8000 up to 0) is over, wraps the timer into one loop of the
 * animation (frame count x the time per frame of its speed), shows the
 * frame it reaches and highlights that frame's number. */
extern "C" void UpdateAnimationPlayer(GraphicsObjectMenu *menu, GraphicsWidgetList *player) {
  if (!menu->previewAnimates)
    return;
  int frame = player->timer;
  if (frame < 0 && frame >= PREVIEW_START_DELAY)
    return;
  u8 **const game = &gSaveWriteRecord;
  int count = GetObjectArtFrameCount(*game, menu->selectorObject, menu->animation);
  int duration = target_022010b8[GetObjectArtRate(*game, menu->selectorObject, menu->animation)];
  unsigned wrapped = (unsigned)frame % (duration * count);
  player->timer = wrapped;
  for (int i = 0; i < 4; i++) {
    GraphicsWidget *number = &menu->previewFrameNumbers[i];
    SetControlVisibility(number, 1);
    SetSpriteAnimationIndex(number->image, (short)(FRAME_NUMBER_NONE_ICON + i));
  }
  for (int i = 0; i < 4; i++)
    SetControlVisibility(&menu->previewFrames[i], 0);
  int selected = (wrapped / duration) % count;
  SetControlVisibility(&menu->previewFrames[selected], 1);
  /* The image address is computed as an integer (0xC8 = image):
   * previewFrameNumbers[i].image compiles differently here. */
  for (int i = 0; i < count; i++) {
    if (i == selected)
      SetSpriteAnimationIndex((u8 *)((unsigned)&menu->previewFrameNumbers[i] + 0xc8),
                              (short)(FRAME_NUMBER_SHOWN_ICON + i));
    else
      SetSpriteAnimationIndex((u8 *)((unsigned)&menu->previewFrameNumbers[i] + 0xc8),
                              (short)(FRAME_NUMBER_ICON + i));
  }
}
