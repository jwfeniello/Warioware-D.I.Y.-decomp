/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSoundEditorSelection_021f48f8 ov018_021f48f8_usa_RestoreSoundEditorSelection
#define GetCurrentSoundSelectionValue target_021f78e4
#define GetCurrentSoundSelectionByte target_021f78a0
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshotNoAnim target_021f4620
#define MemCopyAsm target_020956d8
#define SetControlVisibility target_0200ea20
#define RefreshSoundPatternView_021f4af8 target_021f4af8
#define PlaySoundEffect target_02005ba4
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define HasActiveSoundPattern target_021f7958
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music.h"
extern "C" {
void SaveSongUndoSnapshotNoAnim(u8 *, u8 *), MemCopyAsm(u8 *, MusicSong *, int),
    RefreshSoundPatternView_021f4af8(u8 *, int, int), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int);
int GetCurrentSoundSelectionValue(u8 *), GetCurrentSoundSelectionByte(u8 *),
    IsSoundPatternInactive_021ed3c8(MusicSong *, int), HasActiveSoundPattern(u8 *);
extern MusicSong *gMusicSong;
extern int target_021a2bfc; /* probably the currently selected slot */
}

/* Probably the redo button's action: calls SaveSongUndoSnapshotNoAnim, installs callback 12 on
 * `control`, copies the whole song kept at editor + 0x1e9e8 over gMusicSong
 * (MemCopyAsm takes the source first), then refreshes the pattern view,
 * telling it whether the song option byte (GetCurrentSoundSelectionValue) or
 * the tempo (GetCurrentSoundSelectionByte) changed. Clears the flag at
 * editor + 0x209e9, which picks the button animation in
 * AnimatePatternPlaybackButton. */
extern "C" void RestoreSoundEditorSelection_021f48f8(u8 *editor,
                                                     u8 *control) {
  SaveSongUndoSnapshotNoAnim(editor, control);
  bool option = GetCurrentSoundSelectionValue(editor) != 0;
  int tempo = GetCurrentSoundSelectionByte(editor);
  {
    MemberCallbackRecord p = {target_0220a244[12].functionAddress,
                              target_0220a244[12].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xa4) = p;
  }
  MemCopyAsm(editor + 0x1e9e8, gMusicSong, sizeof(MusicSong));
  int optionChanged = 0, tempoChanged = 0;
  if (option != GetCurrentSoundSelectionValue(editor))
    optionChanged = 1;
  if (tempo != GetCurrentSoundSelectionByte(editor))
    tempoChanged = 1;
  RefreshSoundPatternView_021f4af8(editor, optionChanged, tempoChanged);
  if (IsSoundPatternInactive_021ed3c8(gMusicSong, target_021a2bfc)) {
    if (HasActiveSoundPattern(editor))
      SetControlVisibility(editor + 0xb91c, 1);
    else
      SetControlVisibility(editor + 0xb91c, 0);
  }
  PlaySoundEffect(editor + 0x25a0, 16);
  editor[0x209e9] = 0;
}
