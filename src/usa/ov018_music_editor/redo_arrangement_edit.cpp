#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
void SaveSongUndoSnapshotNoAnim(ArrangementScene *, MusicWidget *), MI_CpuCopy8(u8 *, MusicSong *, int),
    RefreshSoundPatternView_021f4af8(ArrangementScene *, int, int),
    SetControlVisibility(MusicWidget *, int), PlaySoundEffect(MusicSound *, int);
int GetShownSongOption(ArrangementScene *), GetShownSongTempo(ArrangementScene *),
    IsPatternInUse(MusicSong *, int), HasBlankPatternSlot(ArrangementScene *);
extern MusicSong *gMusicSong;
extern int gArrangementSelectedSlot; /* selected slot */
}

#define SOUND_REDO 16

/* Redo of the arrangement scene, the counterpart of
 * RestoreSoundEditorSelection_021f47d8: calls SaveSongUndoSnapshotNoAnim
 * (probably saving the song for undo), gives `button` table handler 12 in
 * callbackA4, copies redoSong over gMusicSong and refreshes the pattern
 * view, telling it whether the option or the tempo changed. Shows
 * usedSlotButtons[0] when the selected slot is in use and a blank slot is
 * left, plays sound 16 and clears redoAvailable. */
extern "C" void RedoArrangementEdit(ArrangementScene *scene, MusicWidget *button) {
  SaveSongUndoSnapshotNoAnim(scene, button);
  bool option = GetShownSongOption(scene) != 0;
  int tempo = GetShownSongTempo(scene);
  {
    MemberCallbackRecord p = {gArrangementCallbacks[12].functionAddress,
                              gArrangementCallbacks[12].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&button->callbackA4 = p;
  }
  MI_CpuCopy8(scene->redoSong, gMusicSong, sizeof(MusicSong));
  int optionChanged = 0, tempoChanged = 0;
  if (option != GetShownSongOption(scene))
    optionChanged = 1;
  if (tempo != GetShownSongTempo(scene))
    tempoChanged = 1;
  RefreshSoundPatternView_021f4af8(scene, optionChanged, tempoChanged);
  if (IsPatternInUse(gMusicSong, gArrangementSelectedSlot)) {
    if (HasBlankPatternSlot(scene))
      SetControlVisibility(&scene->usedSlotButtons[0], 1);
    else
      SetControlVisibility(&scene->usedSlotButtons[0], 0);
  }
  PlaySoundEffect(&scene->soundEffects, SOUND_REDO);
  scene->redoAvailable = 0;
}
