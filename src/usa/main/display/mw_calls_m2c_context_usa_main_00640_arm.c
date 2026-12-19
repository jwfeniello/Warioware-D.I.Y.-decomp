/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetHelpText main_020176c4_usa_context
#define RestartHelpText target_02017330
/* NAMES END */
#include "wwdiy/scene.h"

void RestartHelpText();

/* Shows another text on the help line, from its start. The same text again
 * runs on. */
void SetHelpText(SceneHelpText *helpText, const char *text) {
    if (helpText->text == text) {
        return;
    }
    RestartHelpText(helpText);
    helpText->text = text;
}
