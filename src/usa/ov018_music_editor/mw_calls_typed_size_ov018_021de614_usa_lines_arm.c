/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayDrumPatternPreview ov018_021de614_usa_lines
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"

extern int NNS_SndArcPlayerStartSeqArcEx();
extern s8 target_021fb120[]; /* pan index -> pan */
extern u8 target_021fb128[]; /* volume index -> volume */
extern unsigned long long _s32_div_f();
extern void NNS_SndPlayerSetVolume();
extern void SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();

#define DRUM_SEQ_ARC 6 /* sequence archive of the drum sounds */

/* Plays drum `drum` of the kit of song pattern `pattern` on `player`
 * (sequence kit * 14 + drum of archive 6), the rhythm-track counterpart of
 * PlayInstrumentPatternPreview: full volume and centred pan with
 * fixedVolume, else the pattern's rhythm-track volume and pan. The tempo
 * ratio is the BPM of `tempo` relative to 120. */
void  PlayDrumPatternPreview(MusicSong *song, int pattern, int tempo, unsigned char drum, void *player, int playerNo, unsigned char fixedVolume)
{
  MusicPattern *data;
  unsigned short ratio; 

  data = &song->patterns[pattern];
  NNS_SndArcPlayerStartSeqArcEx(player, playerNo, -1, -1, DRUM_SEQ_ARC, drum + MUSIC_DRUM_IDS * (u8)data->drum_kit);
  if ( fixedVolume != 0 )
  {
    NNS_SndPlayerSetVolume(player, 127);
    SndPlayerSetTrackPan(player, 0xFFFF, 0);
  }
  else
  {
    NNS_SndPlayerSetVolume(player, target_021fb128[(u8)data->volume[MUSIC_RHYTHM_TRACK]]);
    SndPlayerSetTrackPan(player, 0xFFFF, target_021fb120[(u8)data->pan[MUSIC_RHYTHM_TRACK]]);
  }
  ratio = _s32_div_f(MUSIC_TEMPO_BPM(tempo) << 8, 120);
  NNS_SndPlayerSetTempoRatio(player, ratio);
}
