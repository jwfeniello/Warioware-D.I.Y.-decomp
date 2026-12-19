/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTopNotice ov005_0220356c_usa_ShowTransferModeIndicator
#define SetControlVisibility target_0200ea20
#define SetBoardScreen target_021fa784
#define ShowTopNoticeSprites target_021fa520
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
void SetBoardScreen(CenterScene *, int layout), SetControlVisibility(void *, int),
    ShowTopNoticeSprites(CenterScene *, int), SetSpriteAnimationIndex(unsigned char *, short);
}
struct MotionFlags {
  unsigned char forward : 1, other : 7;
};
struct Sprite {
  unsigned char bytes[368];
};
#define NOTICE_TITLE (((Sprite *)(bytes + 0x32c4))[2].bytes) /* scene->noticeSprites[2] */
#define ANIM_NOTICE_WIRELESS 207
#define ANIM_NOTICE_CHALLENGE 208

#define scene ((CenterScene *)bytes)

/* Slides the clipboard with a notice's title on the top screen in or out, with
 * the notice's page on the touch screen: the "Wireless Communication Notice"
 * (`wireless`) or the "Challenge Entry Notice". */
extern "C" void ShowTopNotice(unsigned char *bytes, int shown, int wireless) {
  if (shown) {
    SetBoardScreen(scene, wireless ? CENTER_LAYOUT_NOTICE0 : CENTER_LAYOUT_NOTICE1);
    SetControlVisibility(&scene->noticeList, 1);
    ((MotionFlags *)&scene->noticeList.motion[8])->forward = 1;
    ShowTopNoticeSprites(scene, 0);
    SetControlVisibility(NOTICE_TITLE, 1);
    SetSpriteAnimationIndex(NOTICE_TITLE + 200, wireless ? ANIM_NOTICE_WIRELESS : ANIM_NOTICE_CHALLENGE);
  } else {
    ((MotionFlags *)&scene->noticeList.motion[8])->forward = 0;
  }
}
