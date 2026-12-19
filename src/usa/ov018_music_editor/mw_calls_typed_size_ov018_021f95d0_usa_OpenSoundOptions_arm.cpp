/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundOptions ov018_021f95d0_usa_OpenSoundOptions
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define OpenSoundOptions_data_0220c434 target_0220c434
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoIMenuBase target_020c165c
#define gMessageBank target_021a2760
#define __dynamic_cast target_020b6384
#define GetMessageString target_0200c3cc
#define HideSongGeneratorPages target_021f99f8
#define SetPromptLayout target_02038880
#define ShowPromptChoice2 target_02038290
/* NAMES END */

#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback, target_0220c3dc[], OpenSoundOptions_data_0220c434;
extern u8 gTypeInfoCDisplayObject[], gTypeInfoIMenuBase[], gMessageBank[];
u8 *__dynamic_cast(void *, u8 *, u8 *, int);
int GetMessageString(u8 *, int);
void HideSongGeneratorPages(SongGeneratorPanel *),
    SetPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ShowPromptChoice2(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    SetControlVisibility(void *, int), SetEntryAnimation(MusicWidget *, int, int);
}

/* Shows the generator's summary prompt (message messageBase + 4): hides
 * the option controls and, when the parent is of class 020c165c, lays out
 * the prompt in it with the panel's callbacks, shows list264C, summaryList
 * and the six summary widgets: [0]-[2] at animation animBase, [3] the
 * random / chosen choice, [4] the level and [5] the style (animation
 * animBase + choice). widgets2724[0] gets animation animBase in any case. */
extern "C" void OpenSoundOptions(SongGeneratorPanel *panel) {
  u8 *editor = (u8 *)panel->parent;
  if (editor)
    editor = __dynamic_cast(editor, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
  HideSongGeneratorPages(panel);
  if (editor) {
    SetPromptLayout(
        editor, 1, 0, 30, 21, 4, 2, 24, 4, (u8 *)panel->promptE8,
        GetMessageString(gMessageBank, panel->messageBase + 4),
        panel->promptE2, 6, 1, 6, 11, 12);
    ShowPromptChoice2(editor, panel->prompt, OpenSoundOptions_data_0220c434, target_0220c3dc[10],
                    target_0220c3dc[26], gNoCallback, gNoCallback);
    SetControlVisibility(&panel->list264C, 1);
    SetControlVisibility(&panel->summaryList, 1);
    for (int i = 0; i <= 2; i++) {
      SetControlVisibility(&panel->summary[i], 1);
      SetEntryAnimation(&panel->summary[i], 0, panel->animBase);
    }
    for (int i = 3; i <= 5; i++)
      SetControlVisibility(&panel->summary[i], 1);
    SetEntryAnimation(&panel->summary[3], 0,
                    panel->animBase + (panel->randomOptions[2].value ? 1 : 0));
    SetEntryAnimation(&panel->summary[4], 1, panel->animBase + panel->level);
    SetEntryAnimation(&panel->summary[5], 2, panel->animBase + panel->style);
  }
  SetEntryAnimation(&panel->widgets2724[0], 0, panel->animBase);
}
