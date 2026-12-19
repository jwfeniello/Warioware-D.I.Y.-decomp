/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectKindTab ov005_021fce78_usa_signed_state
#define SetEntryAnimation target_02011960
#define FinishSpriteImageAnimation target_0200ac00
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_exchange.h"
void FinishSpriteImageAnimation();
void SetEntryAnimation();
void HighlightControl();
/* Frames of a tab: 0 plain, 1 chosen, 2 cannot be chosen. */

/* Highlights the tab of a kind (Games, Records, Comics) over the shelf. With
 * `locked` the other tabs are greyed and the list takes no touches (a received
 * product fits one shelf only). */
void SelectKindTab(CenterScene *scene, int kind, int animated, int locked) {
    int frame;
    int tabs;
    int chosen;
    int tab;
    int i;

    tab = 0;
    switch (kind) {
    case SAVE_KIND_GAME:
        break;
    case SAVE_KIND_COMIC:
        tab = 2;
        break;
    case SAVE_KIND_RECORD:
        tab = 1;
        break;
    }
    i = 0;
    do {
        if (locked != 0) {
            frame = 2;
        } else {
            frame = 0;
        }
        SetEntryAnimation((i * (int) sizeof(MenuSprite)) + (void *) scene->kindTabs, frame, 0);
        i += 1;
    } while (i <= 2);
    tabs = (int) scene->kindTabs;
    if (animated != 0) {
        HighlightControl(scene, (tab * (int) sizeof(MenuSprite)) + tabs, 1, 1);
    } else {
        chosen = (tab * (int) sizeof(MenuSprite)) + tabs;
        SetEntryAnimation(chosen, 1, 0);
        FinishSpriteImageAnimation(chosen + 0xC8);
    }
    scene->kindTabList.flags = (unsigned char) ((scene->kindTabList.flags & ~SCENE_CONTROL_LOCKED) | (((unsigned int)locked << 31) >> 24));
}
