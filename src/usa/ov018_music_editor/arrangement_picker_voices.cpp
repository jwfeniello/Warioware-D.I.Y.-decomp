#include "wwdiy/music_editor.h"
#include "wwdiy/scene.h"

extern "C" {
extern int gMusicEditTrack;
extern MusicSong *gMusicSong;
extern unsigned char gMusicEditorMode;  /* editor mode flag (ToggleSoundEditorMode) */
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames);
void HandleNoteEditorStopButton(NoteEditor *editor, MusicWidget *button);
void ToggleSoundEditorMode(NoteEditor *editor, MusicWidget *button);
void DestructSoundPlayer(void *);
void DestructSprite(void *);
void DestructImageBuffer(void *);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)(void *));
void DestructDisplayContainer(void *);
void DestructDisplayContainerBase(void *);
void OperatorDelete_02002878(void *);
void SlideHelpTextIn(void *scene);
void SlideHelpTextOut(void *scene);
void ReturnMessageBar(void *scene);
void CopyTilemapRectangle(BgLayer *to, int x, int y, int width, int height, MusicImage *from, int fromX,
                          int fromY);
void SetSoundEditorPanelVisibilityWide_021f7428(ArrangementScene *scene, int visible);
void SetSongTrackInstrument(ArrangementScene *scene, unsigned char track, int instrument);
void ShowButtonHint(ArrangementScene *scene, MusicWidget *widget, int index);
void ClearMotion(void *motion);
void SetMusicWidgetPosition(MusicWidget *widget, int x, int y);
void SetMotionOffset(MusicWidget *widget, int x, int y);
void SetSpriteAnimationIndex(void *image, int animation);
void MI_CpuCopy8(const void *source, void *destination, unsigned size);
}

#define FIRST_TRACK_PLAYER 11  /* sequence player of the song's track 0 */
#define TRACK_PLAYERS 4
#define DRUM_PLAYER 15
#define ANIM_UNDO_REDO 404     /* the undo button as "redo", probably */

/* Puts the overview's frame (overview[50]) over the part of the pattern
 * and the track the score shows. */
extern "C" void PositionOverviewFrame(volatile NoteEditor *editor) {
  editor->overview[50].x = editor->firstVisibleStep * 6 + 80;
  editor->overview[50].y = gMusicEditTrack * 24 + 58;
}

/* Silences the edited song at once (the players of its four tracks and
 * its drums) and lets the picker play its demo phrase again. */
extern "C" void StopNoteEditorVoices(NoteEditor *editor) {
  int track = 0;
  editor->picker.demoPlaying = 1;
  do {
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, 0);
    ++track;
  } while (track < TRACK_PLAYERS);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, 0);
}

/* For the tutorial script (SCRIPT_OP_REFRESH_INSTRUMENTS): stops a song
 * that plays or is paused, as the stop button does, and sets the editor
 * mode flag if it is clear. */
extern "C" void StopSongForTutorial(NoteEditor *editor) {
  if ((unsigned)(editor->playState - 1) <= 1)
    HandleNoteEditorStopButton(editor, &editor->widgets44D4[0]);
  if (gMusicEditorMode == 0)
    ToggleSoundEditorMode(editor, &editor->widgets44D4[2]);
}

/* Deleting destructor of the instrument, volume and pan picker: as
 * DestructInstrumentPicker, then frees the object. */
extern "C" MusicInstrumentPicker *DeletingDestructInstrumentPicker(MusicInstrumentPicker *picker) {
  DestructSoundPlayer(&picker->sounds[4]);
  __cxa_vec_cleanup(picker->sounds, 4, sizeof(MusicSound), DestructSoundPlayer);
  __cxa_vec_cleanup(picker->widgets3EB0, 47, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&picker->list3DD8);
  __cxa_vec_cleanup(picker->widgets458, 40, sizeof(MusicWidget), DestructSprite);
  DestructDisplayContainer(&picker->list380);
  __cxa_vec_cleanup(picker->images[PICKER_DRUM_PREVIEWS], 14, sizeof(picker->images[0]), DestructImageBuffer);
  DestructImageBuffer(picker->images[PICKER_DRUM_ICONS]);
  DestructImageBuffer(picker->images[PICKER_INSTRUMENT_ICONS]);
  DestructImageBuffer(picker->images[PICKER_ICON_BUFFER]);
  DestructDisplayContainerBase(picker);
  OperatorDelete_02002878(picker);
  return picker;
}

/* Scene virtual slots 16 and 17 of the arrangement scene, a pair: the
 * first puts the help text and the message bar away and stops timed
 * messages, the second brings them back. Probably called around a
 * lesson's script. */
extern "C" void HideArrangementHelp(ArrangementScene *scene) {
  ReturnMessageBar(scene);
  SlideHelpTextOut(scene);
  ((SceneBase *)scene)->barTextAllowed = 0;
  scene->flags22458[1] = 1;
}

extern "C" void ShowArrangementHelp(ArrangementScene *scene) {
  SlideHelpTextIn(scene);
  ((SceneBase *)scene)->barTextAllowed = 1;
  scene->flags22458[1] = 0;
}

/* Lets the list that holds the picker react to touches again (handler 28,
 * the second answer of a panel prompt). */
extern "C" void UnlockArrangementPicker(ArrangementScene *scene) {
  scene->listA834.flags &= ~SCENE_CONTROL_LOCKED;
}

/* Handler 44 of the arrangement scene, the volume page of the sound
 * settings window: puts the page's frame into the window on main BG1 and
 * hides the bars it covers. */
extern "C" void DrawArrangementPickerFrame(ArrangementScene *scene) {
  CopyTilemapRectangle(&gMainBg1, 2, 1, 28, 19, &scene->images[3], 0, 0);
  SetSoundEditorPanelVisibilityWide_021f7428(scene, 0);
}

/* Handler 85, the instrument page of that window. The rhythm track has a
 * frame of its own, for the drum kits. */
extern "C" void DrawArrangementInstrumentFrame(ArrangementScene *scene) {
  MusicImage *frame;
  if (scene->pickerTrack == MUSIC_RHYTHM_TRACK)
    frame = &scene->images[5];
  else
    frame = &scene->images[4];
  CopyTilemapRectangle(&gMainBg1, 2, 1, 28, 19, frame, 0, 0);
  SetSoundEditorPanelVisibilityWide_021f7428(scene, 0);
}

/* The picker's onInstrumentSelect: gives the chosen instrument, or drum kit
 * on the rhythm track, to the whole song and writes its name. The kits'
 * names follow those of the 48 instruments. */
extern "C" void ApplyArrangementInstrument(ArrangementScene *scene, MusicWidget *button) {
  int instrument = scene->picker.instrument;
  SetSongTrackInstrument(scene, scene->pickerTrack, instrument);
  if (scene->pickerTrack == MUSIC_RHYTHM_TRACK)
    instrument += PICKER_RHYTHM_ICONS;
  ShowButtonHint(scene, button, instrument);
}

/* The same as UnlockArrangementPicker, for handlers 56 and 83 and for
 * handler 78: a prompt has closed. */
extern "C" void UnlockArrangementPickerB(ArrangementScene *scene) {
  scene->listA834.flags &= ~SCENE_CONTROL_LOCKED;
}

extern "C" void UnlockArrangementPickerC(ArrangementScene *scene) {
  scene->listA834.flags &= ~SCENE_CONTROL_LOCKED;
}

/* Silences the song for the stop and pause buttons: the players of its
 * four tracks and of its drums. */
extern "C" void StopArrangementVoices(ArrangementScene *) {
  for (int track = 0; track < TRACK_PLAYERS; ++track)
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, 0);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, 0);
}

/* The same with a fade-out, for leaving the screen. */
extern "C" void FadeArrangementVoices(ArrangementScene *, int fadeFrames) {
  for (int track = 0; track < TRACK_PLAYERS; ++track)
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, fadeFrames);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, fadeFrames);
}

/* Puts the bar of a song slot at a position, without any motion. */
extern "C" void PlaceArrangementBar(ArrangementScene *scene, int slot, short x, short y) {
  MusicWidget *bar = &scene->widgets[slot + ARRANGE_SLOT_WIDGETS];
  ClearMotion(&bar->motion);
  SetMusicWidgetPosition(bar, x, y);
  SetMotionOffset(bar, 0, 0);
}

/* First half of an undo: saves the song as it is for a redo, and the undo
 * button changes its picture. */
extern "C" void SaveArrangementRedo(ArrangementScene *scene) {
  if (scene->undoAvailable != 0)
    SetSpriteAnimationIndex(&scene->widgetsCADC[0].image, ANIM_UNDO_REDO);
  MI_CpuCopy8(gMusicSong, scene->redoSong, MUSIC_SONG_SIZE);
  scene->undoAvailable = 0;
  scene->redoAvailable = 1;
}
