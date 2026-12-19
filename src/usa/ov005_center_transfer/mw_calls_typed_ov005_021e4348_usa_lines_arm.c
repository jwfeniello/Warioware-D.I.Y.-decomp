/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNextNoticePage ov005_021e4348_usa_lines
#define SetFooterButton target_0220185c
#define DrawNoticePage target_021e452c
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void DrawNoticePage(CenterScene *scene, int title, int text);

/* The second page of the notice: "Back" instead of "Next", and "OK" when it
 * opened by itself. */
void ShowNextNoticePage(CenterScene *scene)
{
  if (scene->noticePage == 0) {
    SetFooterButton(scene, CENTER_BUTTON_PREVIOUS, 1, 0);
  }
  if (scene->noticePage < CENTER_NOTICE_LAST_PAGE) {
    scene->noticePage = scene->noticePage + 1;
  }
  if (scene->noticePage == CENTER_NOTICE_LAST_PAGE) {
    SetFooterButton(scene, CENTER_BUTTON_NEXT, 0, 1);
    if (scene->noticeOnEntry != '\0') {
      SetFooterButton(scene, CENTER_BUTTON_STAMP_OK, 1, 0);
    }
    DrawNoticePage(scene, CENTER_MESSAGE(0xb2), CENTER_MESSAGE(0xb1));
  }
  scene->root.flags = scene->root.flags & ~0x80u;
  return;
}
