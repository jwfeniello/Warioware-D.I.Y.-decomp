/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmSoundEditorSaveRoute ov018_021eff44_usa_ConfirmSoundEditorSaveRoute
#define gArrangementOwnSong target_021a2bf8
#define gMusicSong target_021a2c1c
#define gArrangementHighlightedSlot target_021a2bf4
#define gArrangementCallbacks target_0220a244
#define StartDisplayFade target_02012198
#define SetBgLayersVisibility_021f4430 target_021f4430
#define gSaveWorkBuffer target_021a5d24
#define gMusicImportPattern target_021a2c9c
#define CopySongPattern target_02031e70
#define gArrangementSelectedSlot target_021a2bfc
#define MemCopyAsm target_020956d8
#define InitBlankRecord target_02031ebc
#define StartMotionDelay target_0200f274
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
/* Class shapes for the callback table: the table holds member functions of
 * the scene class, and a static_cast to a member of the base at 0x38
 * (SceneBase38) gives the -112 adjustment that other handlers subtract by
 * hand. */
struct SceneBase0 {
  u8 base[56];
};
struct SceneBase38 {
  int entry;
};
struct SceneClass : SceneBase0, SceneBase38 {};
typedef void (SceneClass::*Action)();
typedef void (SceneBase38::*Binding)();
extern "C" {
extern Action gArrangementCallbacks[];
extern u8 target_021a2b75; /* probably the track copy mode */
extern u8 target_021a2b6b;
extern MusicSong *gArrangementOwnSong; /* own song, saved by BeginSoundSelection */
extern MusicSong *gMusicSong;
extern u8 gSaveWorkBuffer[];
extern int target_021a2be4; /* pattern to copy a track from, or -1 */
extern int gArrangementHighlightedSlot; /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern int gMusicImportPattern, gArrangementSelectedSlot /* selected slot */, target_021a2c20, target_021a2c08;
void StartDisplayFade(u8 *, int, int, int, int),
    SetBgLayersVisibility_021f4430(ArrangementScene *, int),
    MemCopyAsm(MusicSong *, u8 *, int), CopySongPattern(MusicSong *, MusicSong *, int, int),
    InitBlankRecord(u8 *), StartMotionDelay(void *, int);
}

/* Confirms the slot highlighted (gArrangementHighlightedSlot) in ARRANGE_HIGHLIGHTING.
 * In the track copy mode (target_021a2b75) it becomes the copy source
 * target_021a2be4; while another record's song is shown (otherSongShown)
 * it goes to gMusicImportPattern. Both show the list control with table
 * handler 59 or 13, clear bit 7 of listA834's flags and call
 * SetBgLayersVisibility_021f4430(16). Otherwise, probably when a pattern
 * was picked from another record: saves the own song (gArrangementOwnSong) as
 * the undo song, CopySongPattern(own song, gMusicSong, highlighted slot,
 * selected slot) (probably copies the highlighted pattern into the
 * selected slot), makes the own song gMusicSong again, restores
 * target_021a2c20 from target_021a2c08, clears target_021a2b6b, clears the
 * record at gSaveWorkBuffer and installs table handler 27 in callbackEC. */
extern "C" void ConfirmSoundEditorSaveRoute(ArrangementScene *scene) {
  if (target_021a2b75) {
    StartDisplayFade(scene->listControl, 2, 16, 1, 1);
    *(Binding *)&((MusicListControl *)scene->listControl)->callback =
        static_cast<Binding>(gArrangementCallbacks[59]);
    scene->listA834.flags &= ~128;
    SetBgLayersVisibility_021f4430(scene, 16);
    target_021a2be4 = gArrangementHighlightedSlot;
    return;
  }
  if (scene->otherSongShown) {
    StartDisplayFade(scene->listControl, 2, 16, 1, 1);
    *(Binding *)&((MusicListControl *)scene->listControl)->callback =
        static_cast<Binding>(gArrangementCallbacks[13]);
    scene->listA834.flags &= ~128;
    SetBgLayersVisibility_021f4430(scene, 16);
    gMusicImportPattern = gArrangementHighlightedSlot;
    return;
  }
  MemCopyAsm(gArrangementOwnSong, scene->undoSong, sizeof(MusicSong));
  scene->undoAvailable = 1;
  CopySongPattern(gArrangementOwnSong, gMusicSong, gArrangementHighlightedSlot,
                  gArrangementSelectedSlot);
  target_021a2c20 = target_021a2c08;
  gMusicSong = gArrangementOwnSong;
  target_021a2b6b = 0;
  InitBlankRecord(gSaveWorkBuffer);
  StartMotionDelay(&scene->vtable38, 32);
  *(Binding *)&scene->callbackEC = static_cast<Binding>(gArrangementCallbacks[27]);
  StartDisplayFade(scene->listControl, 2, 16, 1, 1);
}
