/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayChannelPatternPreview_021f41a4 ov018_021f41a4_usa_PlayChannelPatternPreview
#define gMusicSong target_021a2c1c
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
#define GetCurrentSoundSelectionByte target_021f78a0
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Track {
  u8 data[276];
};
extern "C" {
extern u8 target_0219f010[], *gMusicSong, target_021fef80[];
extern s8 target_021fef78[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short);
int _s32_div_f(int, int);
}

extern "C" {
int GetCurrentSoundSelectionByte(u8 *);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, int);
}

extern "C" void PlayChannelPatternPreview_021f41a4(u8 *s, int track,
                                                             int bank,
                                                             int channel,
                                                             int note) {
  u8 *part;
  if (!target_0219f010[0xd0])
    return;
  u8 **const game = &gMusicSong;
  part = (u8 *)&((Track *)((*game) + 7))[track];
  u8 *player = s + 0x2578 + 8 * channel;
  int instrument = (part + channel)[0x10a];
  NNS_SndArcPlayerStartSeqArcEx(player, bank, -1, -1, instrument / 8,
                  (instrument % 8) * 25 + note);
  NNS_SndPlayerSetVolume(player, target_021fef80[(part + channel)[0x100]]);
  int pan = target_021fef78[(part + channel)[0x105]];
  SndPlayerSetTrackPan(player, 65535, pan);
  int speed = GetCurrentSoundSelectionByte(s);
  int tempo = speed == -1 ? 120 : speed * 10 + 60;
  NNS_SndPlayerSetTempoRatio(player, _s32_div_f(tempo * 256, 120));
  u8 *widget = s + 0xce94 + (channel + 11) * 368;
  SetControlVisibility(widget, 1);
  SetSpriteAnimationIndex(widget + 0xc8, 334);
}
