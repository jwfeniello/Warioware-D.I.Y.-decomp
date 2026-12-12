/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSoundEditorSelection_021f48f8 ov018_021f48f8_usa_RestoreSoundEditorSelection
#define SetControlVisibility target_0200ea20
#define GetCurrentSoundSelectionValue target_021f78e4
#define GetCurrentSoundSelectionByte target_021f78a0
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshotNoAnim target_021f4620
#define MemCopyAsm target_020956d8
#define RefreshSoundPatternView_021f4af8 target_021f4af8
#define PlaySoundEffect target_02005ba4
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define HasActiveSoundPattern target_021f7958
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
void SaveSongUndoSnapshotNoAnim(u8 *, u8 *), MemCopyAsm(u8 *, u8 *, int),
    RefreshSoundPatternView_021f4af8(u8 *, int, int), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int);
int GetCurrentSoundSelectionValue(u8 *), GetCurrentSoundSelectionByte(u8 *), IsSoundPatternInactive_021ed3c8(u8 *, int),
    HasActiveSoundPattern(u8 *);
extern u8 *gMusicSong;
extern int target_021a2bfc;
}
extern "C" void RestoreSoundEditorSelection_021f48f8(u8 *editor,
                                                               u8 *control) {
  SaveSongUndoSnapshotNoAnim(editor, control);
  bool active = GetCurrentSoundSelectionValue(editor) != 0;
  int old = GetCurrentSoundSelectionByte(editor);
  {
    MemberCallbackRecord p = {target_0220a244[12].functionAddress,
                              target_0220a244[12].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xa4) = p;
  }
  MemCopyAsm(editor + 0x1e9e8, gMusicSong, 0x19e7);
  int changed = 0, selectionChanged = 0;
  if (active != GetCurrentSoundSelectionValue(editor))
    changed = 1;
  if (old != GetCurrentSoundSelectionByte(editor))
    selectionChanged = 1;
  RefreshSoundPatternView_021f4af8(editor, changed, selectionChanged);
  if (IsSoundPatternInactive_021ed3c8(gMusicSong, target_021a2bfc)) {
    if (HasActiveSoundPattern(editor))
      SetControlVisibility(editor + 0xb91c, 1);
    else
      SetControlVisibility(editor + 0xb91c, 0);
  }
  PlaySoundEffect(editor + 0x25a0, 16);
  editor[0x209e9] = 0;
}
