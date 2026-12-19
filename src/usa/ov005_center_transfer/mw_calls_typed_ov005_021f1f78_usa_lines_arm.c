/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPreviousChallengeNotice ov005_021f1f78_usa_lines
#define SetFooterButton target_0220185c
#define DrawNoticePage target_021e452c
/* NAMES END */
#include "wwdiy/center.h"
extern void DrawNoticePage();
extern void SetFooterButton();

/* Back to the first page of the challenge's notice. */
void ShowPreviousChallengeNotice(CenterScene *scene)
{
    if (scene->noticePage == 1) {
        SetFooterButton((int)scene, CENTER_BUTTON_STORE_NEXT, 1, 0);
        SetFooterButton((int)scene, CENTER_BUTTON_STORE_PREVIOUS, 0, 1);
        SetFooterButton((int)scene, CENTER_BUTTON_STORE_BACK, 1, 0);
    }
    if (0 < scene->noticePage) {
        scene->noticePage = scene->noticePage + -1;
    }
    DrawNoticePage(scene, CENTER_MESSAGE(0x9D), CENTER_MESSAGE(0x9B));
    scene->root.flags = scene->root.flags & ~0x80u;
    return;
}
