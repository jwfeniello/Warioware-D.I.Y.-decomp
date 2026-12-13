/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSoundEditorMode ov018_021e5934_usa_typed
#define ActivateSoundPanelControl ov018_021e6820_usa_typed
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateTrackIndicatorSprite target_021eb0cc
#define StartWidgetMotionAnimated target_0200f954
#define AnimatePromptTextFromTable target_02037cf8
#define StartPanelScrollTracks target_021e01e4
#define RevertPendingScoreEdit target_021e9fbc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern void StartWidgetMotionAnimated();
extern void ActivateButtonAndPlaySound();
extern void AnimatePromptTextFromTable();
extern void StartPanelScrollTracks();
extern void RevertPendingScoreEdit();
extern void UpdateTrackIndicatorSprite();

/* The editor mode flag data_020c0b57, read through its absolute address
 * (a literal-pool constant; the extern global would add a relocation).
 * While it is set, UpdateTrackIndicatorSprite places the indicator on the
 * edited track and SelectMusicEditorTrack stops the old track's player. */
#define SOUND_EDITOR_MODE (*(u8 *)0x20c0b57u)

/* Button handler: toggles the editor mode flag, shows the button pressed
 * while the mode is on, animates its prompt text and updates the track
 * indicator. */
void ToggleSoundEditorMode(NoteEditor *editor, MusicWidget *button)
{
  SOUND_EDITOR_MODE = SOUND_EDITOR_MODE == 0;
  ActivateButtonAndPlaySound((int)editor, button, SOUND_EDITOR_MODE, 1, SOUND_EDITOR_MODE == 0);
  AnimatePromptTextFromTable(editor, button, SOUND_EDITOR_MODE == 0, 0);
  UpdateTrackIndicatorSprite(editor);
}

/* Button handler: reverts the pending score edit, animates widgets314C[11]
 * and clears bit 0 of its motionFlags, then scrolls the panel's track list
 * back to shift 0. */
void ActivateSoundPanelControl(NoteEditor *editor, MusicWidget *button)
{
  ActivateButtonAndPlaySound((int)editor, button, 0, 1, 0);
  RevertPendingScoreEdit(editor);
  StartWidgetMotionAnimated(&editor->widgets314C[11]);
  editor->widgets314C[11].motionFlags &= ~1u;
  editor->trackListShift = 0;
  StartPanelScrollTracks(editor);
}
