/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMicrogameMusicStep main_02033c84_usa_PlayMicrogameMusicStep
#define gMusicVolumeLevels target_020b7d50
#define gMusicPanLevels target_020b7d58
#define GetGameSongInstrument target_02031580
#define GetGameSongVolume target_02031560
#define GetGameSongPan target_02031570
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define GetGameSongNote target_02031538
#define GetGameSongDrum target_0203154c
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/music.h"
extern "C" {
// data_0219f010: byte 0xd0 is set while sound is on (PlaySoundIfEnabled).
extern u8 target_0219f010[];
// data_020b7d50: volume per volume index 0-4 (0, 32, 64, 96, 127).
extern u8 gMusicVolumeLevels[];
// data_020b7d58: pan per pan index 0-4 (-64, -32, 0, 32, 64); [5] is 0.
extern signed char gMusicPanLevels[];
// The note of a melodic track and the drum of a rhythm row at a step of
// pattern 0 of the game's song (MUSIC_NO_NOTE for none), and the track's
// volume index, pan index and instrument (track 4: the drum kit).
int GetGameSongNote(u8 *game, int track, int step),
    GetGameSongDrum(u8 *game, int row, int step),
    GetGameSongInstrument(u8 *game, int track), GetGameSongVolume(u8 *game, int track);
u8 GetGameSongPan(u8 *game, int track);
// (handle, player, bank, priority, sequence archive, index in the archive)
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    NNS_SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
}

#define SOUND_ON 0xd0
#define ALL_TRACKS 65535           // track bit mask
#define PAN_LAST 5

// Display slot 15 (update), at every new step of the microgame clock: plays
// step `step` (mod 32) of pattern 0 of the game's song. Every melodic note
// starts on the track's player and every drum hit on the drum player, with
// the track's volume and pan (mirrored when `mirror`, the runtime's flipX),
// sped up by tempo / 120 and raised by 6 semitones per 120 bpm (whole
// semitones). Nothing plays when the music is off, there is no game or
// the sound is off.
extern "C" void PlayMicrogameMusicStep(MicrogameDisplay *display, int step,
                                       int tempo, int mirror) {
  if (!display->musicOn || !display->game || !target_0219f010[SOUND_ON])
    return;
  step %= MUSIC_STEPS;
  unsigned short speed = (tempo << 8) / MICROGAME_TEMPO_BASE;
  for (int track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
    int note = GetGameSongNote(display->game, track, step);
    if (note != MUSIC_NO_NOTE) {
      int instrument = GetGameSongInstrument(display->game, track);
      NNS_SndArcPlayerStartSeqArcEx(display->notePlayers[track], track + DISPLAY_NOTE_PLAYER, -1, -1,
                                    instrument / MUSIC_INSTRUMENT_GROUP,
                                    (instrument % MUSIC_INSTRUMENT_GROUP) * MUSIC_NOTE_SLOTS + note);
      NNS_SndPlayerSetVolume(
          display->notePlayers[track],
          gMusicVolumeLevels[GetGameSongVolume(display->game, track)]);
      u8 pan = GetGameSongPan(display->game, track);
      if (mirror)
        pan = 4 - pan;
      if (pan > PAN_LAST)
        pan = PAN_LAST;
      NNS_SndPlayerSetTrackPan(display->notePlayers[track], ALL_TRACKS, gMusicPanLevels[pan]);
      int pitch = ((tempo * DISPLAY_PITCH_PER_TEMPO) / MICROGAME_TEMPO_BASE - DISPLAY_PITCH_PER_TEMPO) &
                  ~(DISPLAY_SEMITONE - 1);
      NNS_SndPlayerSetTempoRatio(display->notePlayers[track], speed);
      NNS_SndPlayerSetTrackPitch(display->notePlayers[track], ALL_TRACKS, pitch);
    }
  }
  for (int row = 0; row < MUSIC_DRUM_ROWS; row++) {
    int drum = GetGameSongDrum(display->game, row, step);
    if (drum != MUSIC_NO_NOTE) {
      int kit = GetGameSongInstrument(display->game, MUSIC_RHYTHM_TRACK);
      u8 *handle = display->drumPlayer;
      NNS_SndArcPlayerStartSeqArcEx(handle, DISPLAY_DRUM_PLAYER, -1, -1, DISPLAY_DRUM_ARCHIVE,
                                    kit * MUSIC_DRUM_IDS + drum);
      NNS_SndPlayerSetVolume(
          handle, gMusicVolumeLevels[GetGameSongVolume(display->game, MUSIC_RHYTHM_TRACK)]);
      u8 pan = GetGameSongPan(display->game, MUSIC_RHYTHM_TRACK);
      if (mirror)
        pan = 4 - pan;
      if (pan > PAN_LAST)
        pan = PAN_LAST;
      NNS_SndPlayerSetTrackPan(handle, ALL_TRACKS, gMusicPanLevels[pan]);
      int pitch = ((tempo * DISPLAY_PITCH_PER_TEMPO) / MICROGAME_TEMPO_BASE - DISPLAY_PITCH_PER_TEMPO) &
                  ~(DISPLAY_SEMITONE - 1);
      NNS_SndPlayerSetTempoRatio(handle, speed);
      NNS_SndPlayerSetTrackPitch(handle, ALL_TRACKS, pitch);
    }
  }
}
