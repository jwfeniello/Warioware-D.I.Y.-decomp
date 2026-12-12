/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayInstrumentPatternPreview ov018_021de4fc_usa_PlayInstrumentPatternPreview
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Track {
  u8 data[276];
};
extern "C" {
extern u8 target_021fb128[];
extern s8 target_021fb120[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short);
int _s32_div_f(int, int);
}

extern "C" void PlayInstrumentPatternPreview(
    u8 *song, int track, int channel, int speed, int note, u8 *player, int bank,
    u8 fixedVolume, u8 quiet) {
  u8 *part = ((Track *)(song + 7))[track].data;
  int instrument = (part + channel)[0x10a];
  NNS_SndArcPlayerStartSeqArcEx(player, bank, -1, -1, instrument / 8,
                  (instrument % 8) * 25 + note);
  if (fixedVolume) {
    NNS_SndPlayerSetVolume(player, 127);
    SndPlayerSetTrackPan(player, 65535, 0);
  } else {
    unsigned volume;
    int index = (part + channel)[0x100];
    if (quiet)
      volume = (unsigned)target_021fb128[index] >> 1;
    else
      volume = target_021fb128[index];
    NNS_SndPlayerSetVolume(player, volume);
    SndPlayerSetTrackPan(player, 65535, target_021fb120[(part + channel)[0x105]]);
  }
  NNS_SndPlayerSetTempoRatio(player, _s32_div_f((speed * 10 + 60) * 256, 120));
}
