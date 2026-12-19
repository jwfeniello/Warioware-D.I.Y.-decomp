/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNextChallengeNotice ov005_021f1edc_usa_lines
#define SetFooterButton target_0220185c
#define DrawNoticePage target_021e452c
/* NAMES END */
#include "wwdiy/center.h"
extern void DrawNoticePage();
extern void SetFooterButton();

/* The second page of the challenge's notice, with "Previous" and the
 * stamped "OK" instead of "Next". */
void ShowNextChallengeNotice(CenterScene *scene)
{
    if (scene->noticePage == 0) {
        SetFooterButton((int)scene, CENTER_BUTTON_STORE_PREVIOUS, 1, 0);
    }
    if (scene->noticePage < 1) {
        scene->noticePage = scene->noticePage + 1;
    }
    if (scene->noticePage == 1) {
        SetFooterButton((int)scene, CENTER_BUTTON_STORE_NEXT, 0, 1);
        SetFooterButton((int)scene, CENTER_BUTTON_STORE_STAMP_OK, 1, 0);
        DrawNoticePage(scene, CENTER_MESSAGE(0x9D), CENTER_MESSAGE(0x9C));
    }
    scene->root.flags = scene->root.flags & ~0x80u;
    return;
}
