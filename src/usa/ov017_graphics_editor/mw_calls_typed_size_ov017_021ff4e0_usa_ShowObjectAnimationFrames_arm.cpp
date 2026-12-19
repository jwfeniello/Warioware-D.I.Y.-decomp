/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpAnimationPlayer ov017_021ff4e0_usa_ShowObjectAnimationFrames
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define SetUpAnimationPlayer_data_022010ac target_022010ac
#define GetObjectArtFrameCount target_02031458
#define GetObjectArtRate target_020310a4
#define SetMotionOffset target_0200e560
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern short SetUpAnimationPlayer_data_022010ac[]; /* previewSpeedIcon animation for each animation speed */
/* The frame count and the speed of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int), GetObjectArtRate(u8 *, int, int);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *, short),
    SetMotionOffset(GraphicsWidgetList *, short, short);
}

/* Icons of previewFrameNumbers[i], as in UpdateObjectAnimationFrame. */
#define FRAME_NUMBER_ICON 122       /* + i: a frame of the animation */
#define FRAME_NUMBER_SHOWN_ICON 126 /* + i: the frame shown */
#define FRAME_NUMBER_NONE_ICON 130  /* + i: no such frame */
#define SIZE_ICON 78                /* + object size */
#define PREVIEW_START_DELAY -32768  /* timer before the animation starts */

/* Sets up the animation player for the shown animation (selectorObject,
 * animation) drawn at object size `size`: it animates only with two or
 * more frames and is hidden without frames; the play clock starts at
 * -0x8000 and the player at (104, 94). Shows the speed icon, the frame
 * numbers (frame 0 highlighted), the size icon, and frame 0. */
extern "C" void SetUpAnimationPlayer(GraphicsObjectMenu *menu, int size) {
  u8 **owner = &gSaveManagerHigh.game;
  int frames = GetObjectArtFrameCount(*owner, menu->selectorObject, menu->animation);
  menu->previewAnimates = frames >= 2;
  SetControlVisibility(&menu->previewList, frames != 0);
  menu->previewList.timer = PREVIEW_START_DELAY;
  SetMotionOffset(&menu->previewList, 104, 94);
  {
    short speedIcon = ((short *)SetUpAnimationPlayer_data_022010ac)[(GetObjectArtRate(
        *owner, menu->selectorObject, menu->animation))];
    SetSpriteAnimationIndex(menu->previewSpeedIcon.image, speedIcon);
  }
  /* previewFrameNumbers is reached from a byte pointer to the menu at its
   * offset 0xBC88: the member form (or a pointer to it) compiles
   * differently. */
  u8 *scene = (u8 *)menu;
  for (int i = 0; i < 4; i++)
    SetSpriteAnimationIndex(((GraphicsWidget *)(scene + 0xbc88))[i].image, i + FRAME_NUMBER_NONE_ICON);
  for (int i = 0; i < frames; i++)
    SetSpriteAnimationIndex(((GraphicsWidget *)(scene + 0xbc88))[i].image,
                            i + (i == 0 ? FRAME_NUMBER_SHOWN_ICON : FRAME_NUMBER_ICON));
  SetSpriteAnimationIndex(menu->previewSizeIcon.image, size + SIZE_ICON);
  for (int i = 0; i < 4; i++)
    SetControlVisibility(&menu->previewFrames[i], 0);
  for (int i = 0; i < frames; i++)
    SetControlVisibility(&menu->previewFrames[i], i == 0);
}
