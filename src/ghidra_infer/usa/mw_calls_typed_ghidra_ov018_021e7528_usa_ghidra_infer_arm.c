/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitTrackPanSelection ov018_021e7528_usa_ghidra_infer
#define gMusicEditTrack target_021a2c48
#define ConfigureScoreWindow target_021ea214
#define SetPromptTextImmediate target_02039814
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 SetPromptTextImmediate();
extern u8 *GetMessageString();
extern u8 gMessageBank[];
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern u8 *gMusicEditSong;
extern void SetSoundEditorPanelFlags_021e6f48();
extern void ConfigureScoreWindow();
extern void SetMusicSettingSpriteFrame10C();

/* Stores the pan index chosen in the editor (pickerValue) as the pan
 * of the edited track in the pattern being edited (pan[gMusicEditTrack]),
 * then refreshes the score, resets the pan sprite, shows prompt 0x130006 and
 * clears the panel flags. */
void CommitTrackPanSelection(NoteEditor *editor)
{
  int track;
  u8 *patternBase; /* the pattern's address minus the 7-byte song header */
  u8 *trackByte;

  track = gMusicEditTrack;
  patternBase = gMusicEditPatternIndex * sizeof(MusicPattern) + gMusicEditSong;
  trackByte = patternBase + gMusicEditTrack;
  trackByte[MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_PAN_OFFSET] = (u8)editor->pickerValue;
  /* ConfigureScoreWindow uses only the editor; the extra arguments
   * reproduce the values the retail code leaves in r1-r3; calling it with
   * the editor alone compiles differently. */
  ConfigureScoreWindow(editor, trackByte, track, patternBase);
  SetMusicSettingSpriteFrame10C(editor, 0);
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x130006));
  SetSoundEditorPanelFlags_021e6f48(editor, 0);
}
