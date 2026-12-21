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
