/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMicrogameMusicStep main_02033c84_usa_PlayMicrogameMusicStep
#define GetMusicTrackParam2 target_02031580
#define GetMusicTrackParam0 target_02031560
#define GetMusicTrackParam1 target_02031570
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define GetMicrogameMusicCell_02031538 target_02031538
#define GetMicrogameMusicCell_0203154c target_0203154c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], target_020b7d50[];
extern signed char target_020b7d58[];
int GetMicrogameMusicCell_02031538(u8 *, int, int), GetMicrogameMusicCell_0203154c(u8 *, int, int),
    GetMusicTrackParam2(u8 *, int), GetMusicTrackParam0(u8 *, int);
u8 GetMusicTrackParam1(u8 *, int);
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
}

extern "C" void PlayMicrogameMusicStep(u8 *scene, int beat,
                                                         int tempo,
                                                         int mirror) {
  if (!scene[0x1184] || !(*(u8 **)(scene + 4)) || !target_0219f010[0xd0])
    return;
  beat %= 32;
  unsigned short speed = (tempo << 8) / 120;
  for (int i = 0; i < 4; i++) {
    int note = GetMicrogameMusicCell_02031538((*(u8 **)(scene + 4)), i, beat);
    if (note != -1) {
      int instrument = GetMusicTrackParam2((*(u8 **)(scene + 4)), i);
      NNS_SndArcPlayerStartSeqArcEx(scene + 0x1098 + i * 8, i + 11, -1, -1, instrument / 8,
                      (instrument % 8) * 25 + note);
      NNS_SndPlayerSetVolume(
          scene + 0x1098 + i * 8,
          target_020b7d50[GetMusicTrackParam0((*(u8 **)(scene + 4)), i)]);
      u8 pan = GetMusicTrackParam1((*(u8 **)(scene + 4)), i);
      if (mirror)
        pan = 4 - pan;
      if (pan > 5)
        pan = 5;
      SndPlayerSetTrackPan(scene + 0x1098 + i * 8, 65535, target_020b7d58[pan]);
      int pitch = ((tempo * 384) / 120 - 384) & ~63;
      NNS_SndPlayerSetTempoRatio(scene + 0x1098 + i * 8, speed);
      NNS_SndPlayerSetTrackPitch(scene + 0x1098 + i * 8, 65535, pitch);
    }
  }
  for (int i = 0; i < 4; i++) {
    int note = GetMicrogameMusicCell_0203154c((*(u8 **)(scene + 4)), i, beat);
    if (note != -1) {
      int instrument = GetMusicTrackParam2((*(u8 **)(scene + 4)), 4);
      u8 *handle = scene + 0x10b8;
      NNS_SndArcPlayerStartSeqArcEx(handle, 15, -1, -1, 6, instrument * 14 + note);
      NNS_SndPlayerSetVolume(
          handle, target_020b7d50[GetMusicTrackParam0((*(u8 **)(scene + 4)), 4)]);
      u8 pan = GetMusicTrackParam1((*(u8 **)(scene + 4)), 4);
      if (mirror)
        pan = 4 - pan;
      if (pan > 5)
        pan = 5;
      SndPlayerSetTrackPan(handle, 65535, target_020b7d58[pan]);
      int pitch = ((tempo * 384) / 120 - 384) & ~63;
      NNS_SndPlayerSetTempoRatio(handle, speed);
      NNS_SndPlayerSetTrackPitch(handle, 65535, pitch);
    }
  }
}
