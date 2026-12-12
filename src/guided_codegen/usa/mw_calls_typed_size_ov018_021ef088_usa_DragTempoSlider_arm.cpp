/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragTempoSlider ov018_021ef088_usa_DragTempoSlider
#define gMusicSong target_021a2c1c
#define GetTouchPosition target_020059b4
#define GetCurrentSoundSelectionByte target_021f78a0
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateTempoIndexDigits target_021f3698
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern u8 target_020c97d8[];
extern MusicSong *gMusicSong;
unsigned short *GetTouchPosition(u8 *);
int GetCurrentSoundSelectionByte(u8 *);
void PlaySoundEffect(u8 *, int), SetEntryAnimation(u8 *, int, int),
    UpdateSongLengthTimeDigits(u8 *), UpdatePlaybackTimeDigits(u8 *), UpdateTempoIndexDigits(u8 *);
}

/* Drags the tempo slider knob `knob` (x at +20) with the stylus, from the
 * positions saved by BeginSoundControlEdit, within x = 171..243. Left of
 * 207 each 6 px is one tempo step down from 5 (after a 3 px dead zone), from
 * 207 each 3 px is one step up from 6, giving tempo 0-18. A changed tempo
 * plays sound effect 58. Stores the tempo in gMusicSong, its BPM in editor
 * +0x1c5ec, and refreshes the slider animation and time digits. */
extern "C" void DragTempoSlider(u8 *editor, u8 *knob) {
  int touch = GetTouchPosition(target_020c97d8)[0];
  int x = *(int *)(editor + 0x1c5d4) + touch - *(int *)(editor + 0x1c5d8);
  if (x > 243)
    x = 243;
  if (x < 171)
    x = 171;
  *(short *)(knob + 20) = x;
  int tempo;
  if (x < 207) {
    int dx = 207 - x;
    dx -= 3;
    tempo = 5;
    while (tempo > 0) {
      if (dx < 6)
        break;
      dx -= 6;
      --tempo;
    }
    if (tempo < 0)
      tempo = 0;
  } else {
    int dx = x - 207;
    tempo = 6;
    while (tempo < 18) {
      if (dx < 3)
        break;
      dx -= 3;
      ++tempo;
    }
    if (tempo > 18)
      tempo = 18;
  }
  *(int *)(editor + 0x1c5dc) = x;
  if (tempo != (u8)gMusicSong->tempo)
    PlaySoundEffect(editor + 0x25a0, 58);
  gMusicSong->tempo = (u8)tempo;
  SetEntryAnimation(editor + 0xd454, 0, (u8)tempo);
  int current = GetCurrentSoundSelectionByte(editor); /* tempo index */
  int bpm;
  if (current == -1)
    bpm = 120;
  else
    bpm = current * 10 + 60;
  *(int *)(editor + 0x1c5ec) = bpm;
  UpdateSongLengthTimeDigits(editor);
  UpdatePlaybackTimeDigits(editor);
  UpdateTempoIndexDigits(editor);
}
