/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPanelScrollTracks ov018_021e01e4_usa_StartPanelScrollTracks
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define gMusicEditTrack target_021a2c48
#define ToggleSoundSubPanel target_021e68f0
#define gNoteEditorCallbacks target_02207820
#define UpdateTrackSelectorSprite target_021eadfc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern int gMusicEditTrack;
extern MusicCallback gNoteEditorCallbacks[]; /* member-function table */
void ToggleSoundSubPanel(NoteEditor *, MusicWidget *), UpdateTrackSelectorSprite(NoteEditor *),
    ClearMotion(void *),
    PushShownMotionKeyframe(void *, unsigned short, int, int, int, int);
}
/* MusicWidget.motionFlags as bits: bit 0 is tested as a bitfield, since
 * `(motionFlags & 1) == 0` compiles differently. */
struct Flags {
  unsigned char active : 1;
  unsigned char unused : 7;
};

/* While bit 0 of panelWidgets[0].motionFlags is clear (the sub panel is
 * closed): calls ToggleSoundSubPanel and, for a melodic track, gives
 * panelWidgets[0] table entry 80 as its callback5C. Otherwise, for a
 * melodic track, slides panelWidgets[0], [2] and [1] to
 * y = 70 - 13 * trackListShift, sets bit 0 of their motionFlags and
 * updates the track selector sprite. */
extern "C" void StartPanelScrollTracks(NoteEditor *editor) {
  MusicWidget *first;
  MusicWidget *second;
  MusicWidget *third;
  short distance;
  if (((Flags *)&editor->panelWidgets[0].motionFlags)->active == 0) {
    ToggleSoundSubPanel(editor, 0);
    if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
      MusicCallback callback = gNoteEditorCallbacks[80];
      callback.word[1] -= 112;
      editor->panelWidgets[0].callback5C = callback;
    }
  } else if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
    first = &editor->panelWidgets[0];
    second = &editor->panelWidgets[2];
    third = &editor->panelWidgets[1];
    distance = 70 - editor->trackListShift * 13;
    ClearMotion(first->motion);
    ClearMotion(second->motion);
    ClearMotion(third->motion);
    PushShownMotionKeyframe(first->motion, 0U, -1, 0, 0, 4);
    PushShownMotionKeyframe(first->motion, 8U, -1, 0, (int)distance, 0);
    PushShownMotionKeyframe(second->motion, 0U, -1, 0, 0, 4);
    PushShownMotionKeyframe(second->motion, 8U, -1, 0, (int)distance, 0);
    PushShownMotionKeyframe(third->motion, 0U, -1, 0, 0, 4);
    PushShownMotionKeyframe(third->motion, 8U, -1, 0, (int)distance, 0);
    first->motionFlags = (u8)((first->motionFlags & ~1) | 1);
    second->motionFlags = (u8)((second->motionFlags & ~1) | 1);
    third->motionFlags = (u8)((third->motionFlags & ~1) | 1);
    UpdateTrackSelectorSprite(editor);
  }
}
