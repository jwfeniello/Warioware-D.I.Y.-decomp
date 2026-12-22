#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
void SaveArrangementRedo(ArrangementScene *, MusicWidget *),
    RefreshSoundPatternView_021f4af8(ArrangementScene *, int, int);
int GetShownSongOption(ArrangementScene *), GetShownSongTempo(ArrangementScene *),
    IsPatternInUse(MusicSong *, int), HasBlankPatternSlot(ArrangementScene *);
extern MusicSong *gMusicSong;
}

#define SOUND_UNDO 15

/* Undo of the arrangement scene, probably run when the undo button's
 * press animation ends: calls SaveArrangementRedo (probably
 * saving the song for redo), gives `button` table handler 29 in
 * callbackA4, copies undoSong over gMusicSong and refreshes the pattern
 * view, telling it whether the option or the tempo changed. Shows
 * usedSlotButtons[0] when the selected slot is in use and a blank slot is
 * left, plays sound 15 and clears undoAvailable. */
extern "C" void UndoArrangementEdit(ArrangementScene *scene, MusicWidget *button) {
  SaveArrangementRedo(scene, button);
  bool option = GetShownSongOption(scene) != 0;
  int tempo = GetShownSongTempo(scene);
  {
    MemberCallbackRecord p = {gArrangementCallbacks[29].functionAddress,
                              gArrangementCallbacks[29].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&button->callbackA4 = p;
  }
  MI_CpuCopy8(scene->undoSong, gMusicSong, sizeof(MusicSong));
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
  PlaySoundEffect(&scene->soundEffects, SOUND_UNDO);
  scene->undoAvailable = 0;
}
