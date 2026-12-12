/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayPatternPreview ov013_021e1890_usa_PlayPatternPreview
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Track {
  u8 data[276];
};
extern "C" {
extern u8 target_0219f010[], *target_021cb850, target_021e215c[];
extern s8 target_021e2164[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, unsigned short);
int _s32_div_f(int, int);
}

extern "C" void PlayPatternPreview(u8 *s, int track,
                                                      int bank, int note) {
  u8 *part;
  if (!target_0219f010[0xd0])
    return;
  u8 **const game = &target_021cb850;
  part = (u8 *)&((Track *)((*game) + 0x107))[track];
  NNS_SndArcPlayerStartSeqArcEx(s + 0x2570, bank, -1, -1, 6, 14 * part[0x10e] + note);
  NNS_SndPlayerSetVolume(s + 0x2570, target_021e215c[part[0x104]]);
  int pan = target_021e2164[part[0x109]];
  SndPlayerSetTrackPan(s + 0x2570, 65535, pan);
  int speed = (*game)[0x101];
  int tempo = speed == -1 ? 120 : speed * 10 + 60;
  NNS_SndPlayerSetTempoRatio(s + 0x2570, _s32_div_f(tempo * 256, 120));
}
