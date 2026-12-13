/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPreviousMedalPage ov010_021df824_usa_related_routine
#define SetControlVisibility target_0200ea20_a2
#define StartWidgetMotionDefault target_0200d75c_a6
#define PlaySoundEffect target_02005ba4_a0
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define UpdateAnimationTimer target_0200d814_a1
/* NAMES END */
#include "wwdiy/diy_data.h"

extern void PlaySoundEffect();
extern void SetSpriteAnimationIndex(unsigned char *, short);
extern void StartWidgetMotionDefault(void *, unsigned short, short, short, short, unsigned char);
extern void UpdateAnimationTimer(void *);
extern void SetControlVisibility(MenuSprite *, int);

/* The previous-page arrow (DIY_DATA_HANDLER_PREVIOUS_PAGE): plays the
 * arrow's pressed motion, moves to the previous page (hiding the arrow on
 * the first one, showing the next-page arrow), shows the page number and
 * starts the slide to the page. */
void ShowPreviousMedalPage(DiyData *data, MenuSprite *arrow) {
  UpdateAnimationTimer(arrow->motion);
  StartWidgetMotionDefault(arrow->motion, 0, DIY_DATA_ANIM_PREVIOUS_PRESSED, 0, 0, 0);
  StartWidgetMotionDefault(arrow->motion, 8, DIY_DATA_ANIM_PREVIOUS, 0, 0, 0);
  arrow->motionFlags &= ~0x2u;
  if (--data->page <= 0) {
    SetControlVisibility(&data->previousPage, 0);
    data->page = 0;
  } else {
    SetControlVisibility(&data->previousPage, 1);
  }
  SetControlVisibility(&data->nextPage, 1);
  SetSpriteAnimationIndex(data->pageNumber.image, (short)(data->page + DIY_DATA_ANIM_PAGE));
  data->scrollFrom = data->scrollX;
  data->scrollTo = data->page * -DIY_DATA_PAGE_WIDTH;
  data->scrollFrames = DIY_DATA_PAGE_FRAMES;
  PlaySoundEffect(data->base.sounds[0], DIY_DATA_SOUND_PAGE);
}
