/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPreviousNoticePage ov005_021e43f4_usa_condition
#define SetFooterButton target_0220185c
#define DrawNoticePage target_021e452c
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void DrawNoticePage(CenterScene *scene, int title, int text);

/* The first page of the notice again: "Next", and the globe (first visit)
 * or "Back". */
void ShowPreviousNoticePage(CenterScene *scene)
{
  if (scene->noticePage == CENTER_NOTICE_LAST_PAGE) {
    SetFooterButton(scene, CENTER_BUTTON_NEXT, 1, 0);
    SetFooterButton(scene, CENTER_BUTTON_PREVIOUS, 0, 1);
  }
  if (0 < scene->noticePage) {
    scene->noticePage = scene->noticePage + -1;
  }
  if (scene->noticePage == 0) {
    {
        int button;
        switch (scene->noticeOnEntry) {
        default:
            button = CENTER_BUTTON_LEAVE;
            break;
        case 0:
            button = CENTER_BUTTON_BACK;
            break;
        }
        SetFooterButton(scene, button, 1, 0);
    }
    SetFooterButton(scene, CENTER_BUTTON_PREVIOUS, 0, 1);
  }
  DrawNoticePage(scene, CENTER_MESSAGE(0xb2), CENTER_MESSAGE(0xb0));
  scene->root.flags = scene->root.flags & ~0x80u;
  return;
}
