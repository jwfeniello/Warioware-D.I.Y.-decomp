/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSoundControlGrid ov018_021f1d08_usa_RestoreSoundControlGrid
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetControlVisibility target_0200ea20
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
struct Flags {
  unsigned char padding : 3, active : 1, rest : 4;
};
extern "C" {
extern u8 gMessageBank[];
/* Layout records of songSettings (same format as the table at 0220b5dc). */
extern ArrangementLayout target_0220ad1c[];
int GetMessageString(u8 *, int);
void SetSelectionPromptLayout(ArrangementScene *, int, int, int, int, int, int, int, int, MusicImage *, int,
                     int, int, int, int, int, int),
    ConfigurePromptWindow_0203812c(ArrangementScene *, MusicWidgetList *, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(MusicWidget *, int),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, int, int);
}

#define ANIM_MARKER_ON 176  /* widgetsCE94[10] while gridFlags[2] is set */
#define ANIM_MARKER_OFF 174

/* Opens a selection prompt (message 0x160009, frame images[0]) on
 * trackPickerList with table handlers 97, 45, 44 and 43, sets gridFlags[0] and
 * [1], and sets gridFlags[3] if bit 3 of the flags of any of
 * widgetsCE94[11]-[15] is set. widgetsCE94[10] gets animation 176 and the
 * row of pickerTrack (y = 70 + 20 * track) while gridFlags[2] is set,
 * else animation 174 at y 110. Shows widgetsA90C[3] if flags22458[0] is
 * set, and slides widgetsA90C[2] to the layout position of songSettings[1]
 * and songSettings[1] 32 px below it (ResetPanelCursorPositions swaps them
 * back). */
extern "C" void RestoreSoundControlGrid(ArrangementScene *scene) {
  SetSelectionPromptLayout(scene, 1, 0, 30, 21, 9, 2, 12, 2, &scene->images[0],
                  GetMessageString(gMessageBank, 0x160009), 544, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p97, p45, p44, p43;
  p43 = target_0220a244[43];
  p43.encodedThisAdjustment -= 112;
  p44 = target_0220a244[44];
  p44.encodedThisAdjustment -= 112;
  p45 = target_0220a244[45];
  p45.encodedThisAdjustment -= 112;
  p97 = target_0220a244[97];
  p97.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_0203812c(scene, &scene->trackPickerList, p97, p45, p44, p43);
  scene->gridFlags[0] = 1;
  scene->gridFlags[1] = 1;
  for (int i = 0; i < 5; ++i) {
    if (((Flags *)&scene->widgetsCE94[i + 11].flags)->active)
      scene->gridFlags[3] = 1;
  }
  if (scene->gridFlags[2]) {
    SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_ON);
    scene->widgetsCE94[10].y = scene->pickerTrack * 20 + 70;
  } else {
    SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_OFF);
    scene->widgetsCE94[10].y = 110;
  }
  if (scene->flags22458[0])
    SetControlVisibility(&scene->widgetsA90C[3], 1);
  short y = target_0220ad1c[1].y, x = target_0220ad1c[1].x;
  MoveWidgetToAbsolutePositionAlt(&scene->widgetsA90C[2], x, y, 8, 4);
  MoveWidgetToAbsolutePositionAlt(&scene->songSettings[1], x, y + 32, 8, 4);
}
