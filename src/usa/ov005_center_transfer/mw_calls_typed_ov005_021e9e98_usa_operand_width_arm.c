/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadWiiStocking ov005_021e9e98_usa_operand_width
#define IsWindowOpen target_02202b54
#define ReadPartnerCommand target_021e5a34
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Step, shipping: the Wii tells what became of the product (wiiCommand);
 * the window then closes. */
void ReadWiiStocking(CenterScene *scene) {
    unsigned int command;

    if (IsWindowOpen(scene) == 0) {
        return;
    }
    command = ReadPartnerCommand(scene->link, 1);
    scene->wiiCommand = command;
    switch (command) {
    case CENTER_LINK_NONE:
        break;
    case CENTER_LINK_KEPT:
    case CENTER_LINK_RETURNED:
    case CENTER_LINK_KEPT_CATALOG:
        scene->requestStep = gNoCallback;
        return;
    default:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        scene->linkFailed = 1;
        return;
    }
}
