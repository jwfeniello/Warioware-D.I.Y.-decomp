/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySceneSequenceVoice ov027_021e0e3c_usa_PlaySceneSequenceVoice
#define SetEntryAnimation target_02011960
#define ResetMusicSceneGlobalsAndInit target_021e145c
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define ShiftLeft6 target_020346b8
#define GetTempoScaledValue target_02034698
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850, target_021e1454[], target_0219f010[];
extern signed char ResetMusicSceneGlobalsAndInit[];
void SetEntryAnimation(u8 *, int, int),
    NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
int ShiftLeft6(int, int), GetTempoScaledValue(int, int);
}

extern "C" void PlaySceneSequenceVoice(u8 *s, int track,
                                                          int sequence,
                                                          int note) {
  u8 strength;
  u8 pan;
  u8 **record = &target_021cb850;
  u8 *voice = *record + 0x107 + track * 0x114;
  strength = voice[0x104];
  u8 level = (target_021e1454[strength] * (*(int *)(s + 0xd1c0))) >> 12;
  pan = voice[0x109];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(s + 0xa4f0, 0, 1);
    if (pan >= 2)
      SetEntryAnimation(s + 0xa660, 0, 1);
  }
  if (strength)
    *(int *)(s + 0xd180) = strength << 12;
  if (*(int *)(s + 0xd180) > 16384)
    *(int *)(s + 0xd180) = 16384;
  if (target_0219f010[208]) {
    NNS_SndArcPlayerStartSeqArcEx(s + 0xd14c, sequence, -1, -1, 6, note + voice[0x10e] * 14);
    NNS_SndPlayerSetVolume(s + 0xd14c, level);
    SndPlayerSetTrackPan(s + 0xd14c, 65535, ResetMusicSceneGlobalsAndInit[pan]);
    int tempo = (*record)[257];
    tempo = tempo == -1 ? 120 : tempo * 10 + 60;
    int speed = ShiftLeft6(tempo, *(int *)(s + 0xd1d0));
    NNS_SndPlayerSetTempoRatio(s + 0xd14c, GetTempoScaledValue(tempo, *(int *)(s + 0xd1d0)));
    NNS_SndPlayerSetTrackPitch(s + 0xd14c, 65535, speed);
  }
}
