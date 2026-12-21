#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "WFC Settings". */
void SelectWfcSettingsCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_SETTINGS;
    HighlightWfcCard(scene, card);
    return;
}
