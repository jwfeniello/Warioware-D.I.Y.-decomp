/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragTempoSlider ov018_021ef088_usa_DragTempoSlider
#define gMusicSong target_021a2c1c
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define GetShownSongTempo target_021f78a0
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateTempoIndexDigits target_021f3698
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gTouchInput[];
extern MusicSong *gMusicSong;
unsigned short *GetTouchPosition(u8 *);
int GetShownSongTempo(ArrangementScene *);
void PlaySoundEffect(MusicSound *, int), SetEntryAnimation(MusicWidget *, int, int),
    UpdateSongLengthTimeDigits(ArrangementScene *), UpdatePlaybackTimeDigits(ArrangementScene *),
    UpdateTempoIndexDigits(ArrangementScene *);
}

#define SLIDER_LEFT 171
#define SLIDER_RIGHT 243
#define SLIDER_DEFAULT_X 207 /* knob x of MUSIC_TEMPO_DEFAULT */
#define SOUND_TEMPO_STEP 58

/* Drags the tempo slider knob `knob` with the stylus, from the positions
 * saved by BeginSoundControlEdit, within x = 171..243. Left of 207 each
 * 6 px is one tempo step down from 5 (after a 3 px dead zone), from 207
 * each 3 px is one step up from 6, giving tempo 0-18. A changed tempo
 * plays sound effect 58. Stores the tempo in gMusicSong and its BPM in
 * timing.bpm, and refreshes the tempo sprite (widgetsCE94[4]) and the time
 * digits. */
extern "C" void DragTempoSlider(ArrangementScene *scene, MusicWidget *knob) {
  int touch = GetTouchPosition(gTouchInput)[0];
  int x = scene->sliderX + touch - scene->sliderTouchX;
  if (x > SLIDER_RIGHT)
    x = SLIDER_RIGHT;
  if (x < SLIDER_LEFT)
    x = SLIDER_LEFT;
  knob->x = x;
  int tempo;
  if (x < SLIDER_DEFAULT_X) {
    int dx = SLIDER_DEFAULT_X - x;
    dx -= 3;
    tempo = MUSIC_TEMPO_DEFAULT - 1;
    while (tempo > 0) {
      if (dx < 6)
        break;
      dx -= 6;
      --tempo;
    }
    if (tempo < 0)
      tempo = 0;
  } else {
    int dx = x - SLIDER_DEFAULT_X;
    tempo = MUSIC_TEMPO_DEFAULT;
    while (tempo < MUSIC_TEMPO_MAX) {
      if (dx < 3)
        break;
      dx -= 3;
      ++tempo;
    }
    if (tempo > MUSIC_TEMPO_MAX)
      tempo = MUSIC_TEMPO_MAX;
  }
  scene->sliderLastX = x;
  if (tempo != (u8)gMusicSong->tempo)
    PlaySoundEffect(&scene->soundEffects, SOUND_TEMPO_STEP);
  gMusicSong->tempo = (u8)tempo;
  SetEntryAnimation(&scene->widgetsCE94[4], 0, (u8)tempo);
  int current = GetShownSongTempo(scene); /* tempo index, -1 for 120 BPM */
  int bpm;
  if (current == -1)
    bpm = 120;
  else
    bpm = MUSIC_TEMPO_BPM(current);
  scene->timing.bpm = bpm;
  UpdateSongLengthTimeDigits(scene);
  UpdatePlaybackTimeDigits(scene);
  UpdateTempoIndexDigits(scene);
}
