/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSoundPromptControls ov018_021efd98_usa_ResetSoundPromptControls
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define SetAnimationActive target_0200ee2c
#define gScreens target_020c94f4
#define ConfigurePromptActions_02038290 target_02038290
#define SetControlOffsetYAndRefresh target_0200f67c
#define EnableButtonAndRefresh target_0200e47c
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback; /* empty callback */
extern u8 gMessageBank[];
extern u8 target_021a2b75; /* probably the track copy mode */
extern u8 gScreens[]; /* display settings */
int GetMessageString(u8 *, int);
void SizePromptToText(ArrangementScene *, MusicImage *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(ArrangementScene *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    SetControlVisibility(void *, int), SetAnimationActive(void *, int),
    SetControlOffsetYAndRefresh(MusicWidget *, int), EnableButtonAndRefresh(MusicWidget *);
}

/* Clears bit 7 of flags58 and opens a two-action prompt in the window
 * frame images[0]: message 0x160001 in the track copy mode
 * (target_021a2b75), else 0x160000, with table handlers 61 and 60. Then
 * hides the slot widgets (widgetList), stores 22 at +0x10 of the display
 * settings, stops object0C84's animation, hides widgetsC724[0] and
 * listC124, and gives widgetsC724[1] a y offset of 64 with its animation
 * off. */
extern "C" void ResetSoundPromptControls(ArrangementScene *scene) {
  scene->flags58 &= ~128;
  if (target_021a2b75) {
    SizePromptToText(scene, &scene->images[0],
                    GetMessageString(gMessageBank, 0x160001), 544, 1, 11, 12,
                    20);
  } else {
    SizePromptToText(scene, &scene->images[0],
                    GetMessageString(gMessageBank, 0x160000), 544, 1, 11, 12,
                    20);
  }
  MemberCallbackRecord p61, p60;
  p60 = target_0220a244[60];
  p60.encodedThisAdjustment -= 112;
  p61 = target_0220a244[61];
  p61.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(scene, 0, p61, p60, gNoCallback, gNoCallback,
                  gNoCallback);
  SetControlVisibility(&scene->widgetList, 0);
  *(int *)(gScreens + 16) = 22;
  SetAnimationActive(scene->object0C84, 0);
  SetControlVisibility(&scene->widgetsC724[0], 0);
  SetControlOffsetYAndRefresh(&scene->widgetsC724[1], 64);
  EnableButtonAndRefresh(&scene->widgetsC724[1]);
  SetAnimationActive(&scene->widgetsC724[1], 0);
  SetControlVisibility(&scene->listC124, 0);
}
