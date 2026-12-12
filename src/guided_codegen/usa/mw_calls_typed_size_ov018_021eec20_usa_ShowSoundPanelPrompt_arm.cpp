/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundPanelPrompt ov018_021eec20_usa_ShowSoundPanelPrompt
#define SetupSoundPanel target_021f33b0
#define gEditLock target_021a2c24
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptPositions_02038a28 target_02038a28
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern int gEditLock; /* edit lock, MUSIC_EDIT_* */
extern u8 gMessageBank[];
extern MemberCallbackRecord gNoCallback; /* empty callback */
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int), SetupSoundPanel(ArrangementScene *),
    ConfigurePromptPositions_02038a28(ArrangementScene *, MusicImage *, int, int, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}

/* Button handler: while editing is locked (MUSIC_EDIT_LOCKED) runs
 * SetupSoundPanel directly; otherwise opens prompt 0x160004 in frame
 * images[0] with table handlers 79 and 78 and sets bit 7 of listA834's
 * flags. */
extern "C" void ShowSoundPanelPrompt(ArrangementScene *scene, MusicWidget *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  if (gEditLock == MUSIC_EDIT_LOCKED) {
    SetupSoundPanel(scene);
  } else {
    MemberCallbackRecord points[2] = {
        {target_0220a244[78].functionAddress,
         target_0220a244[78].encodedThisAdjustment - 112},
        {target_0220a244[79].functionAddress,
         target_0220a244[79].encodedThisAdjustment - 112}};
    ConfigurePromptPositions_02038a28(scene, &scene->images[0],
                    GetMessageString(gMessageBank, 0x160004), 544, points[1],
                    points[0], gNoCallback);
    scene->listA834.flags |= 0x80;
  }
}
