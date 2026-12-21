
#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gMessageBank[], gTouchInput[], *gMusicSong;
int IsSoundOptionFlag4Clear(ArrangementScene *, MusicWidget *), GetMessageString(u8 *, int),
    GetDisplayObjectX(MusicWidget *), GetShownSongTempo(ArrangementScene *);
unsigned short *GetTouchPosition(u8 *);
void SetEntryAnimation(MusicWidget *, int, int), ShowBarTextThenDefault(ArrangementScene *, int),
    MI_CpuCopy8(u8 *, u8 *, int), PlaySoundEffect(MusicSound *, int);
}

#define SOUND_GRAB 56

/* Starts dragging the tempo slider knob `knob` (DragTempoSlider reads the
 * fields set here), if IsSoundOptionFlag4Clear allows it: installs the
 * knob's callback74 and callback5C (table handlers 22 and 73), shows
 * songSettings[5] with animation 1 and message 0x17000a, records the knob x
 * (sliderX) and touch x (sliderTouchX), resets sliderLastX to -1, saves
 * the current tempo index (dragStartTempo) and a copy of gMusicSong
 * (pickerSong), and plays sound effect 56. */
extern "C" void BeginSoundControlEdit(ArrangementScene *scene, MusicWidget *knob) {
  if (!IsSoundOptionFlag4Clear(scene, knob))
    return;
  {
    MemberCallbackRecord p = {gArrangementCallbacks[22].functionAddress,
                              gArrangementCallbacks[22].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&knob->callback74 = p;
  }
  {
    MemberCallbackRecord p = {gArrangementCallbacks[73].functionAddress,
                              gArrangementCallbacks[73].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&knob->callback5C = p;
  }
  SetEntryAnimation(&scene->songSettings[5], 0, 1);
  ShowBarTextThenDefault(scene, GetMessageString(gMessageBank, 0x17000a));
  scene->sliderX = GetDisplayObjectX(knob);
  scene->sliderTouchX = *GetTouchPosition(gTouchInput);
  scene->sliderLastX = -1;
  scene->flag1C5E0 = 0;
  scene->dragStartTempo = GetShownSongTempo(scene);
  scene->pickerSongSaved = 1;
  MI_CpuCopy8(gMusicSong, scene->pickerSong, sizeof(MusicSong));
  PlaySoundEffect(&scene->soundEffects, SOUND_GRAB);
}
