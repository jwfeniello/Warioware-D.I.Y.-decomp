#include "wwdiy/scene.h"
#include "wwdiy/decls/main_display.h"


/* Shows another text on the help line, from its start. The same text again
 * runs on. */
void SetHelpText(SceneHelpText *helpText, const char *text) {
    if (helpText->text == text) {
        return;
    }
    RestartHelpText(helpText);
    helpText->text = text;
}
