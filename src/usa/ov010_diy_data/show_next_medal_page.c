#include "wwdiy/diy_data.h"

extern void PlaySoundEffect();
extern void SetSpriteAnimationIndex(unsigned char *, short);
extern void PushShownMotionKeyframe(void *, unsigned short, short, short, short, unsigned char);
extern void ClearMotion(void *);
extern void SetControlVisibility(MenuSprite *, int);

/* The next-page arrow (DIY_DATA_HANDLER_NEXT_PAGE): plays the arrow's
 * pressed motion, moves to the next page (hiding the arrow on the last
 * one, showing the previous-page arrow), shows the page number and starts
 * the slide to the page. */
void ShowNextMedalPage(DiyData *data, MenuSprite *arrow) {
  ClearMotion(arrow->motion);
  PushShownMotionKeyframe(arrow->motion, 0, DIY_DATA_ANIM_NEXT_PRESSED, 0, 0, 0);
  PushShownMotionKeyframe(arrow->motion, 8, DIY_DATA_ANIM_NEXT, 0, 0, 0);
  arrow->motionFlags &= ~0x2u;
  if (++data->page >= DIY_DATA_LAST_PAGE) {
    SetControlVisibility(&data->nextPage, 0);
    data->page = DIY_DATA_LAST_PAGE;
  } else {
    SetControlVisibility(&data->nextPage, 1);
  }
  SetControlVisibility(&data->previousPage, 1);
  SetSpriteAnimationIndex(data->pageNumber.image, (short)(data->page + DIY_DATA_ANIM_PAGE));
  data->scrollFrom = data->scrollX;
  data->scrollTo = data->page * -DIY_DATA_PAGE_WIDTH;
  data->scrollFrames = DIY_DATA_PAGE_FRAMES;
  PlaySoundEffect(data->base.sounds[0], DIY_DATA_SOUND_PAGE);
}
