typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void PlaySoundEffect(MusicSound *, s32);
void SetControlVisibility(void *, s32);
void InitTempoTiming(MusicTiming *, s32);
void RefreshArrangementBarImages(ArrangementScene *);
void UpdatePlaybackTimeDigits(ArrangementScene *);
void UpdateSongLengthTimeDigits(ArrangementScene *);
void UpdateSoundPatternHighlights(ArrangementScene *);
void SaveSongUndoSnapshot(ArrangementScene *);
void NotifyArrangementPattern(ArrangementScene *, s32);
void SetSoundEditorMode(ArrangementScene *, s32);
void SelectArrangementSlot(ArrangementScene *, s32, s32);
void BuildSoundPatternBeatMasks(ArrangementScene *);
void CopySoundPattern(ArrangementScene *, MusicPattern *, MusicPattern *);
extern s32 target_021a2bfc; /* selected slot */
extern MusicSong *gMusicSong;
s32 HasActiveSoundPattern(ArrangementScene *);

#define SOUND_PASTE 0x23

/* Probably finishes copying a pattern: back in ARRANGE_NORMAL, shows the
 * undo button widgetsCADC[0] and widgetsCADC[1], saves an undo snapshot, copies the
 * pattern of the copy source slot (selectSlot, set by
 * BeginPatternCopySelection) over the pattern of the selected slot
 * (target_021a2bfc), then rebuilds the beat masks, bar images and time
 * digits. Shows the pattern menu usedSlotMenu and hides blankSlotMenu and listC124
 * (as for a slot in use), shows usedSlotButtons[0] while some slot is blank
 * (HasActiveSoundPattern), clears bit 7 of flags58, reselects the slot, moves
 * the playback timing to its first step and plays sound 0x23. */
void PasteCopiedSoundPattern(ArrangementScene *scene)
{
  MusicPattern *patterns;
  SetSoundEditorMode(scene, ARRANGE_NORMAL);
  SetControlVisibility(&scene->widgetsCADC[0], 1);
  SetControlVisibility(&scene->widgetsCADC[1], 1);
  SaveSongUndoSnapshot(scene);
  patterns = gMusicSong->patterns;
  CopySoundPattern(scene, &patterns[scene->selectSlot], &patterns[target_021a2bfc]);
  BuildSoundPatternBeatMasks(scene);
  RefreshArrangementBarImages(scene);
  NotifyArrangementPattern(scene, target_021a2bfc);
  UpdateSongLengthTimeDigits(scene);
  UpdatePlaybackTimeDigits(scene);
  SetControlVisibility(&scene->usedSlotMenu, 1);
  SetControlVisibility(&scene->blankSlotMenu, 0);
  SetControlVisibility(&scene->listC124, 0);
  if (HasActiveSoundPattern(scene) != 0)
  {
    SetControlVisibility(&scene->usedSlotButtons[0], 1);
  }
  else
  {
    SetControlVisibility(&scene->usedSlotButtons[0], 0);
  }
  scene->flags58 &= ~0x80;
  UpdateSoundPatternHighlights(scene);
  SelectArrangementSlot(scene, target_021a2bfc, 0);
  NotifyArrangementPattern(scene, target_021a2bfc);
  InitTempoTiming(&scene->timing, target_021a2bfc * MUSIC_STEPS);
  PlaySoundEffect(&scene->soundEffects, SOUND_PASTE);
}
