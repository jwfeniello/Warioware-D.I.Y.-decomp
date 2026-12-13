/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMakerPreviewDrum ov012_021e9cc0_usa_linear_blocks
#define GetGameSongVolume target_02031560
#define GetGameSongPan target_02031570
#define GetGameSongInstrument target_02031580
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern s32 GetGameSongVolume(s32 game, s32 track);
extern s32 GetGameSongPan(s32 game, s32 track);
extern s32 GetGameSongInstrument(s32 game, s32 track);
extern s32 NNS_SndArcPlayerStartSeqArcEx(void *handle, s32 player, s32 bank, s32 priority, s32 seqArc, s32 index);
extern u8 MAKER_GAME_SYMBOL[];
/* The player volume and the track pan of a volume or pan index (0-4). */
extern s8 target_021ea1c8[];
extern u8 target_021ea1d0[];
extern void NNS_SndPlayerSetVolume(void *handle, s32 volume);
extern void SndPlayerSetTrackPan(void *handle, s32 tracks, s8 pan);

/* The rhythm track (MUSIC_RHYTHM_TRACK in wwdiy/music.h): its
 * "instrument" is the drum kit; the drums are sequence archive 6, 14 per
 * kit. */
#define RHYTHM_TRACK 4
#define DRUM_ARCHIVE 6
#define DRUMS_PER_KIT 14

/* The game pointer, read through the symbol's address as an integer: as
 * a pointer the compiler loads the address again for each read and the
 * code differs. */
#define GAME (*(u32 *)((u32)MAKER_GAME_SYMBOL))

/* Plays rhythm hit `drum` of the game's song in the song preview, on the
 * drum sound handle, with the song's drum kit, volume and pan. */
void PlayMakerPreviewDrum(MicrogameMaker *scene, s32 player, s32 drum) {
    s32 kit = GetGameSongInstrument(GAME, RHYTHM_TRACK);
    NNS_SndArcPlayerStartSeqArcEx(scene->drumSound, player, 0xffffffffu, 0xffffffffu, DRUM_ARCHIVE,
                                  (kit * DRUMS_PER_KIT) + drum);
    NNS_SndPlayerSetVolume(scene->drumSound,
                           target_021ea1d0[GetGameSongVolume(GAME, RHYTHM_TRACK)]);
    SndPlayerSetTrackPan(scene->drumSound, 0xffffu,
                         target_021ea1c8[GetGameSongPan(GAME, RHYTHM_TRACK)]);
}
