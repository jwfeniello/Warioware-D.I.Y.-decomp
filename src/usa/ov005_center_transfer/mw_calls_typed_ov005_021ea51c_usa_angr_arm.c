/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectWfcSettingsCard ov005_021ea51c_usa_angr
#define HighlightWfcCard target_021ea6ac
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "WFC Settings". */
void SelectWfcSettingsCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_SETTINGS;
    HighlightWfcCard(scene, card);
    return;
}
