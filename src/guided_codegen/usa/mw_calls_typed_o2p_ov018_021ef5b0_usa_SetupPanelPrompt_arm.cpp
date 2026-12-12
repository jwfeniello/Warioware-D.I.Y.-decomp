/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelPrompt_021ef5b0 ov018_021ef5b0_usa_SetupPanelPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback; /* empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int),
    SizePromptToText(ArrangementScene *, MusicImage *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(ArrangementScene *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
}

/* Entry `index` of the arrangement scene's callback table, adjusted to the
 * scene's base at 0x38. */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = target_0220a244[index];
  p.encodedThisAdjustment -= 112;
  return p;
}

/* Button handler: opens a two-action prompt with message 0x160003 in the
 * window frame images[1], with table handlers 71 and 28 for its actions,
 * and sets bit 7 of listA834's flags (probably hides that list). */
extern "C" void SetupPanelPrompt_021ef5b0(ArrangementScene *scene, MusicWidget *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  SizePromptToText(scene, &scene->images[1],
                  GetMessageString(gMessageBank, 0x160003), 544, 1, 11, 12,
                  20);
  ConfigurePromptActions_02038290(scene, 0, panelCallback(71), panelCallback(28),
                  gNoCallback, gNoCallback, gNoCallback);
  scene->listA834.flags |= 0x80;
}
