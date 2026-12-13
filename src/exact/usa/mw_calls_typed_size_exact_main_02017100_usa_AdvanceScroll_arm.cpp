/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollHelpText main_02017100_usa_AdvanceScroll
#define gScreens target_020c94f4
#define RestartHelpText target_02017330
/* NAMES END */
#include "wwdiy/scene.h"

typedef unsigned int u32;
typedef int s32;

extern "C" void RestartHelpText(SceneHelpText *help);

/* `scroll` wraps at the BG width (20.12). */
#define HELP_SCROLL_MASK ((HELP_TEXT_WIDTH << 12) - 1)
#define TARGET_ENGINES (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE)
#define TARGET_KIND 0x0C   /* GRAPHICS_BG or GRAPHICS_OBJ */
#define TARGET_BG_NUMBER 3

/* Scrolls a help text by `steps` times its speed and writes the scroll to
 * its BG's x scroll in gScreens (BG targets only). First, when a pass has
 * finished while `changed` is clear and a next text waits, the next text
 * becomes the text, the line restarts (RestartHelpText) and `changed` is
 * set. */
extern "C" void ScrollHelpText(SceneHelpText *help, s32 steps) {
    if (help->changed == 0 && help->finished != 0 && help->nextText != 0) {
        help->text = help->nextText;
        RestartHelpText(help);
        help->changed = 1;
    }
    s32 scroll = (help->scroll + help->speed * steps) & HELP_SCROLL_MASK;
    help->scroll = scroll;
    u32 target = help->target;
    switch (target & TARGET_ENGINES) {
    case GRAPHICS_MAIN_ENGINE:
        if ((target & TARGET_KIND) != GRAPHICS_BG)
            return;
        switch (target & TARGET_BG_NUMBER) {
        case 0: gScreens[SCREEN_MAIN].bgScroll[0][0] = help->scroll / 4096; break;
        case 1: gScreens[SCREEN_MAIN].bgScroll[1][0] = help->scroll / 4096; break;
        case 2: gScreens[SCREEN_MAIN].bgScroll[2][0] = help->scroll / 4096; break;
        case 3: gScreens[SCREEN_MAIN].bgScroll[3][0] = help->scroll / 4096; break;
        }
        break;
    case GRAPHICS_SUB_ENGINE:
        if ((target & TARGET_KIND) != GRAPHICS_BG)
            return;
        switch (target & TARGET_BG_NUMBER) {
        case 0: gScreens[SCREEN_SUB].bgScroll[0][0] = help->scroll / 4096; break;
        case 1: gScreens[SCREEN_SUB].bgScroll[1][0] = help->scroll / 4096; break;
        case 2: gScreens[SCREEN_SUB].bgScroll[2][0] = help->scroll / 4096; break;
        case 3: gScreens[SCREEN_SUB].bgScroll[3][0] = help->scroll / 4096; break;
        }
        break;
    }
}
