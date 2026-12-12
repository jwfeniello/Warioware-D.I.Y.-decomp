/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayRecordSequenceVoice ov007_021e2a44_usa_PlayRecordSequenceVoice
#define SetEntryAnimation target_02011960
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
extern u8 *target_021cb850, target_021e41f8[], target_0219f010[];
extern signed char target_021e41f0[];
void SetEntryAnimation(u8 *, int, int),
    NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
int ShiftLeft6(int, int), GetTempoScaledValue(int, int);
}

struct Editor {
  u8 pad[0x11fb0];
  u8 *record;
};

extern "C" void PlayRecordSequenceVoice(u8 *s, int track,
                                                           int sequence,
                                                           int note) {
  u8 strength;
  u8 pan;

  u8 *voice = (*(u8 **)(s + 0x11fb0)) + 0x107 + track * 0x114;
  strength = voice[0x104];
  u8 level = (target_021e41f8[strength] * (*(int *)(s + 0x11f34))) >> 12;
  pan = voice[0x109];
  if (level) {
    if (pan <= 2)
      SetEntryAnimation(s + 0xaa84, 0, 1);
    if (pan >= 2)
      SetEntryAnimation(s + 0xabf4, 0, 1);
  }
  if (strength)
    *(int *)(s + 0x11f50) = strength << 12;
  if (*(int *)(s + 0x11f50) > 16384)
    *(int *)(s + 0x11f50) = 16384;
  if (target_0219f010[208]) {
    NNS_SndArcPlayerStartSeqArcEx(s + 0xf348, sequence, -1, -1, 6, note + voice[0x10e] * 14);
    NNS_SndPlayerSetVolume(s + 0xf348, level);
    SndPlayerSetTrackPan(s + 0xf348, 65535, target_021e41f0[pan]);
    int tempo = ((*(u8 **)(s + 0x11fb0)))[257];
    tempo = tempo == -1 ? 120 : tempo * 10 + 60;
    NNS_SndPlayerSetTempoRatio(s + 0xf348, (unsigned short)((tempo << 8) / 120));
  }
}
