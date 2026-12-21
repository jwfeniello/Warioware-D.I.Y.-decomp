#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
void ShowButtonStateAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int),
    StartDisplayFade(u8 *, int, int, int, int);
extern MusicSong *gMusicSong, *gArrangementOwnSong;
extern u8 target_021a2b6b, target_021a2b60, target_021a2b6a;
extern int target_021a2c20, target_021a2c08;
}

/* Button handler: shows the list control with table handler 68 and saves
 * the shown song in globals: its option (target_021a2b60), tempo
 * (target_021a2b6a), the song pointer (gArrangementOwnSong) and the record
 * index target_021a2c20 (into target_021a2c08), setting target_021a2b6b
 * to 1. ConfirmSoundEditorSaveRoute reads them back. The option and tempo
 * globals are the ones the scene shows in ARRANGE_HIGHLIGHTING mode for
 * another record's song. */
extern "C" void BeginSoundSelection(ArrangementScene *scene, MusicWidget *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  StartDisplayFade(scene->listControl, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {gArrangementCallbacks[68].functionAddress,
                              gArrangementCallbacks[68].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&((MusicListControl *)scene->listControl)->callback = p;
  }
  MusicSong *song = gMusicSong;
  int record = target_021a2c20;
  target_021a2b6b = 1;
  /* Read as unsigned bytes; (u8)song->option loads signed and compiles
   * differently. */
  target_021a2b60 = *(u8 *)&song->option;
  target_021a2b6a = *(u8 *)&song->tempo;
  target_021a2c08 = record;
  gArrangementOwnSong = song;
}
