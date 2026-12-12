/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropArrangementEndMarker ov018_021f0c54_usa_DropArrangementEndMarker
#define gMusicSong target_021a2c1c
#define PlaySoundEffectAlt target_02005bb0
#define gArrangementLayoutX target_0220b5de
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffect target_02005ba4
#define SetArrangementMode target_021f66a4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveArrangementPlaybackToSlot target_021f6550
#define SaveSongUndoSnapshot target_021f4584
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSoundPatternHighlights target_021f4510
#define GetArrangementBarY target_021f44b0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern const short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */
extern MusicSong *gMusicSong;
void HideEditorPanelWithMotion(ArrangementScene *), PlaySoundEffectAlt(MusicSound *, int),
    PlaySoundEffect(MusicSound *, int), SetArrangementMode(ArrangementScene *, int),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, unsigned short, int),
    SetSpriteAnimationIndex(u8 *, int), MoveArrangementPlaybackToSlot(ArrangementScene *, int),
    SaveSongUndoSnapshot(ArrangementScene *), UpdateSongLengthTimeDigits(ArrangementScene *),
    UpdatePlaybackTimeDigits(ArrangementScene *), UpdateSoundPatternHighlights(ArrangementScene *);
short GetArrangementBarY(ArrangementScene *, int);
}

#define SOUND_DROP 51
#define ANIM_END_MARKER 161

/* widgets[ARRANGE_SLOT_WIDGETS + slot].priority, written as byte
 * arithmetic from the scene: the member form folds the 25 into the offset
 * and compiles differently. */
#define BAR_PRIORITY(scene, slot) \
  ((u8 *)(scene) + ((slot) + ARRANGE_SLOT_WIDGETS) * (int)sizeof(MusicWidget))[0xE66C + 0xDE]

/* Ends a drag of the song's end marker: gives `widget` the empty callback
 * for callback74 and callback5C, calls PlaySoundEffectAlt(1)
 * and plays 51, resets the priorities raised by GrabArrangementEndMarker,
 * moves the marker next to the bar of the last slot in the song
 * (endMarkerCount - 1) and gives it table handler 51 and animation 161,
 * sets bit 7 of flags58, returns to ARRANGE_NORMAL and selects the last
 * slot's pattern. If the count changed it saves an undo snapshot, writes
 * the count to pattern_count and refreshes the time digits and pattern
 * highlights. */
extern "C" void DropArrangementEndMarker(ArrangementScene *scene, MusicWidget *widget) {
  HideEditorPanelWithMotion(scene);
  *(MemberCallbackRecord *)&widget->callback74 = gNoCallback;
  *(MemberCallbackRecord *)&widget->callback5C = gNoCallback;
  PlaySoundEffectAlt(&scene->soundEffects, 1);
  PlaySoundEffect(&scene->soundEffects, SOUND_DROP);
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot)
    BAR_PRIORITY(scene, slot) = 0;
  scene->widgetsC1FC[2].priority = 0;
  scene->widgets[ARRANGE_SLOT_CURSOR].priority = 0;
  scene->widgets[ARRANGE_PLAYHEAD].priority = 0;
  scene->widgetsA90C[0].priority = 0;
  scene->widgetsA90C[1].priority = 0;
  scene->widgetsCADC[0].priority = 0;
  scene->widgetsCADC[1].priority = 0;
  int count = scene->endMarkerCount;
  /* x of the bar of slot count - 1 */
  short x = gArrangementLayoutX[(count + ARRANGE_SLOT_WIDGETS - 1) * ARRANGE_LAYOUT_SHORTS];
  int y = GetArrangementBarY(scene, count - 1) - 9; /* the bar's y */
  MoveWidgetToAbsolutePositionAlt(&scene->widgets[ARRANGE_END_MARKER], x + 8, y, 8, 4);
  MemberCallbackRecord cb = target_0220a244[51];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&scene->widgets[ARRANGE_END_MARKER].callback = cb;
  SetSpriteAnimationIndex(scene->widgets[ARRANGE_END_MARKER].image, ANIM_END_MARKER);
  scene->flags58 |= 128;
  SetArrangementMode(scene, ARRANGE_NORMAL);
  MoveArrangementPlaybackToSlot(scene, scene->endMarkerCount - 1);
  /* The (u8) cast matches retail, which reads the count unsigned. */
  if (scene->endMarkerCount != (u8)gMusicSong->pattern_count) {
    SaveSongUndoSnapshot(scene);
    gMusicSong->pattern_count = scene->endMarkerCount;
    UpdateSongLengthTimeDigits(scene);
    UpdatePlaybackTimeDigits(scene);
    UpdateSoundPatternHighlights(scene);
  }
}
