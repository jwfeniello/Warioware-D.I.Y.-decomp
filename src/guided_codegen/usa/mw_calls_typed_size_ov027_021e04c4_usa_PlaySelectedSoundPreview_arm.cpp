/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySelectedSoundPreview ov027_021e04c4_usa_PlaySelectedSoundPreview
#define ActivateButtonAndPlaySound target_02037bd4
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define ShiftLeft6 target_020346b8
#define GetTempoScaledValue target_02034698
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021e1464[][4];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    SetEntryAnimation(u8 *, int, int), PlaySoundEffect(u8 *, int),
    NNS_SndPlayerSetVolume(u8 *, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
int ShiftLeft6(int, int), GetTempoScaledValue(int, int);
}

extern "C" void PlaySelectedSoundPreview(u8 *s, u8 *widget) {
  ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
  SetEntryAnimation(s + 0x8d18 + (widget[188] + 4) * 0x170, 0,
                  *(int *)(s + 0xd1d4) * 8 + 1);
  PlaySoundEffect(s + 0xd154,
                  target_021e1464[*(int *)(s + 0xd1d4)][widget[188]]);
  NNS_SndPlayerSetVolume(s + 0xd154, 127);
  int value = ShiftLeft6(120, *(int *)(s + 0xd1d0));
  NNS_SndPlayerSetTempoRatio(s + 0xd154, GetTempoScaledValue(120, *(int *)(s + 0xd1d0)));
  NNS_SndPlayerSetTrackPitch(s + 0xd154, 65535, value);
}
