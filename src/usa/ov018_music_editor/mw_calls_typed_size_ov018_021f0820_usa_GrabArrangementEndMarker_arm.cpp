/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GrabArrangementEndMarker ov018_021f0820_usa_GrabArrangementEndMarker
#define gMusicSong target_021a2c1c
#define gTouchInput target_020c97d8
#define PlaySoundEffect target_02005ba4
#define IsSoundOptionFlag5Clear target_021f7a48
#define GetTouchPosition target_020059b4
#define gArrangementCallbacks target_0220a244
#define SetArrangementMode target_021f66a4
#define ShowBarTextThenDefault target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define IsArrangementHighlighting target_021f7928
#define IsArrangementPlaying target_021f7940
#define IsArrangementModeAtMost2 target_021f79a0
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gArrangementCallbacks[];
extern MusicSong *gMusicSong;
extern u8 gTouchInput[];
void PlaySoundEffect(MusicSound *, int), SetArrangementMode(ArrangementScene *, int),
    ShowBarTextThenDefault(ArrangementScene *, int), SetSpriteAnimationIndex(u8 *, int);
int IsArrangementHighlighting(ArrangementScene *), IsSoundOptionFlag5Clear(ArrangementScene *),
    IsArrangementPlaying(ArrangementScene *), IsArrangementModeAtMost2(ArrangementScene *);
short GetDisplayObjectX(MusicWidget *), GetDisplayObjectY(MusicWidget *);
unsigned short *GetTouchPosition(u8 *);
}

#define SOUND_SELECT 14
#define SOUND_GRAB 50
#define ANIM_END_MARKER_HELD 162

/* widgets[ARRANGE_SLOT_WIDGETS + slot].priority, written as byte
 * arithmetic from the scene: the member form folds the 25 into the offset
 * and compiles differently. */
#define BAR_PRIORITY(scene, slot) \
  ((u8 *)(scene) + ((slot) + ARRANGE_SLOT_WIDGETS) * (int)sizeof(MusicWidget))[0xE66C + 0xDE]

/* Callback `field` of widget `w` set from entry `index` of the callback
 * table. */
#define SET_CALLBACK(w, field, index)                                          \
  {                                                                            \
    MemberCallbackRecord cb = gArrangementCallbacks[index];                          \
    cb.encodedThisAdjustment -= 112;                                           \
    *(MemberCallbackRecord *)&(w)->field = cb;                                 \
  }

/* Starts dragging the song's end marker (widgets[ARRANGE_END_MARKER]) if
 * IsSoundOptionFlag5Clear allows it, the mode is ARRANGE_DRAGGING_BAR or
 * above but not ARRANGE_PLAYING or ARRANGE_HIGHLIGHTING, and the touch is
 * within -8..24 px in x and -24..-4 px in y of the marker: shows message
 * 0x170002 and animation 162 on the marker, installs table handlers 53
 * and 52 on `widget`, records pattern_count as endMarkerStart and
 * endMarkerCount, lowers the priority of the slot bars, raises that of
 * the buttons, cursors and playhead, and switches to
 * ARRANGE_DRAGGING_END. */
extern "C" void GrabArrangementEndMarker(ArrangementScene *scene, MusicWidget *widget) {
  if (!IsSoundOptionFlag5Clear(scene) || IsArrangementHighlighting(scene) || IsArrangementPlaying(scene) ||
      IsArrangementModeAtMost2(scene))
    return;
  int touchX = GetTouchPosition(gTouchInput)[0],
      touchY = GetTouchPosition(gTouchInput)[1];
  int x = GetDisplayObjectX(&scene->widgets[ARRANGE_END_MARKER]),
      y = GetDisplayObjectY(&scene->widgets[ARRANGE_END_MARKER]);
  scene->grabX = touchX - x;
  scene->grabY = touchY - y;
  if (scene->grabX < -8 || scene->grabX > 24 || scene->grabY < -24 || scene->grabY > -4)
    return;
  PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
  ShowBarTextThenDefault(scene, GetMessageString(gMessageBank, 0x170002));
  SetSpriteAnimationIndex(scene->widgets[ARRANGE_END_MARKER].image, ANIM_END_MARKER_HELD);
  SET_CALLBACK(widget, callback74, 53);
  SET_CALLBACK(widget, callback5C, 52);
  scene->endDragActive = 1;
  PlaySoundEffect(&scene->soundEffects, SOUND_GRAB);
  scene->dragX = 0;
  scene->dragY = 0;
  scene->drag22454 = 0;
  /* The (u8) casts match retail, which reads these song bytes unsigned. */
  scene->endMarkerCount = scene->endMarkerStart = (u8)gMusicSong->pattern_count;
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot)
    BAR_PRIORITY(scene, slot) = 3;
  scene->widgetsC1FC[2].priority = 2;
  scene->widgets[ARRANGE_SLOT_CURSOR].priority = 2;
  scene->widgets[ARRANGE_PLAYHEAD].priority = 2;
  scene->widgetsA90C[0].priority = 1;
  scene->widgetsA90C[1].priority = 1;
  scene->widgetsCADC[0].priority = 1;
  scene->widgetsCADC[1].priority = 1;
  SetArrangementMode(scene, ARRANGE_DRAGGING_END);
}
