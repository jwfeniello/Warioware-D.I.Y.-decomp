/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySceneInstrumentVoice ov027_021e0c74_usa_PlaySceneInstrumentVoice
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

struct ChannelState {
  u8 padding[0xd170];
  int level;
};
struct AudioState {
  u8 padding[0xd12c];
  u8 handles[4][8];
};

extern "C" void PlaySceneInstrumentVoice(u8 *s, int track,
                                                            int sequence,
                                                            int channel,
                                                            int note) {
  u8 strength;
  u8 pan;
  u8 **record = &target_021cb850;
  u8 *voice = *record + 0x107 + track * 0x114;
  strength = (voice + channel)[0x100];
  u8 level = (target_021e1454[strength] * (*(int *)(s + 0xd1c0))) >> 12;
  pan = (voice + channel)[0x105];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(s + 0xa4f0, 0, 1);
    if (pan >= 2)
      SetEntryAnimation(s + 0xa660, 0, 1);
  }
  if (strength)
    ((int *)(s + 0xd170))[channel] = strength << 12;
  if (((int *)(s + 0xd170))[channel] > 16384)
    ((int *)(s + 0xd170))[channel] = 16384;
  if (target_0219f010[208]) {
    int instrument = (voice + channel)[0x10a];
    NNS_SndArcPlayerStartSeqArcEx(((AudioState *)s)->handles[channel], sequence, -1, -1,
                    instrument / 8, note + (instrument % 8) * 25);
    NNS_SndPlayerSetVolume(((AudioState *)s)->handles[channel], level);
    SndPlayerSetTrackPan(((AudioState *)s)->handles[channel], 65535,
                    ResetMusicSceneGlobalsAndInit[pan]);
    int tempo;
    int speed;
    int pitch;
    u8 *output;
    tempo = (*record)[257];
    tempo = tempo == -1 ? 120 : tempo * 10 + 60;
    speed = ShiftLeft6(tempo, *(int *)(s + 0xd1d0));
    pitch = GetTempoScaledValue(tempo, *(int *)(s + 0xd1d0));
    output = s + 0xd12c + channel * 8;
    NNS_SndPlayerSetTempoRatio(output, pitch);
    NNS_SndPlayerSetTrackPitch(output, 65535, speed);
  }
}
