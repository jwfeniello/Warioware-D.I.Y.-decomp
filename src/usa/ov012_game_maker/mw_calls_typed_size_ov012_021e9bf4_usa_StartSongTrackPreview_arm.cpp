/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMakerPreviewNote ov012_021e9bf4_usa_StartSongTrackPreview
#define gSaveManagerHigh target_021cad24
#define GetGameSongInstrument target_02031580
#define GetGameSongVolume target_02031560
#define GetGameSongPan target_02031570
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPan target_0208c3d0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
/* data_ov012_021ea1d0 / 021ea1c8: the player volume and the track pan of
 * a song's volume and pan indexes (0-4). */
extern u8 target_021ea1d0[];
extern signed char target_021ea1c8[];
int GetGameSongInstrument(u8 *game, int track), GetGameSongVolume(u8 *game, int track),
    GetGameSongPan(u8 *game, int track);
void NNS_SndArcPlayerStartSeqArcEx(u8 *handle, int player, int bank, int priority, int seqArc, int index),
    NNS_SndPlayerSetVolume(u8 *handle, int volume), NNS_SndPlayerSetTrackPan(u8 *handle, int tracks, int pan);
}

/* Sequences per instrument in a sequence archive: an instrument's notes
 * are archive instrument / 8, from index (instrument % 8) * 25 on. */
#define INSTRUMENTS_PER_ARCHIVE 8
#define NOTES_PER_INSTRUMENT 25
#define ALL_TRACKS 0xFFFF

/* Plays note `note` of melodic track `track` of the game's song in the
 * song preview, on the track's own sound handle, with the track's
 * instrument, volume and pan. */
extern "C" void PlayMakerPreviewNote(MicrogameMaker *scene, int player, int track, int note) {
  u8 **game = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  int instrument = GetGameSongInstrument(*game, track);
  u8 *handle = scene->trackSounds[track];
  NNS_SndArcPlayerStartSeqArcEx(handle, player, -1, -1, instrument / INSTRUMENTS_PER_ARCHIVE,
                                note + (instrument % INSTRUMENTS_PER_ARCHIVE) * NOTES_PER_INSTRUMENT);
  NNS_SndPlayerSetVolume(handle, target_021ea1d0[GetGameSongVolume(*game, track)]);
  NNS_SndPlayerSetTrackPan(handle, ALL_TRACKS, target_021ea1c8[GetGameSongPan(*game, track)]);
}
