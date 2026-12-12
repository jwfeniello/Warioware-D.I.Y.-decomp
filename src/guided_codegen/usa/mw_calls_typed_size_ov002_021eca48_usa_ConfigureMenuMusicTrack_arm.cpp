/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureMenuMusicTrack ov002_021eca48_usa_ConfigureMenuMusicTrack
#define UpdateSceneActorSprite target_021ed43c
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
extern u8 UpdateSceneActorSprite[];
extern signed char target_021ed434[];
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int), NNS_SndPlayerSetTempoRatio(u8 *, int),
    NNS_SndPlayerSetTrackPitch(u8 *, int, int);
int ShiftLeft6(int, int), GetTempoScaledValue(int, int);
}
struct Player {
  u8 state[8];
};
struct Scene {
  u8 pad[0x2ea3c];
  Player handles[5];
};

extern "C" void ConfigureMenuMusicTrack(
    u8 *scene, u8 *settings, u8 *sequence, int player, int track, int base) {
  int vol;
  int pan;
  int index = (sequence + track)[266];
  u8 *handle = scene + 0x2ea3c + track * 8;
  NNS_SndArcPlayerStartSeqArcEx(handle, player, -1, -1, index / 8, base + 25 * (index % 8));
  vol = (sequence + track)[256];
  pan = (sequence + track)[261];
  NNS_SndPlayerSetVolume(handle, UpdateSceneActorSprite[vol]);
  SndPlayerSetTrackPan(handle, 65535, target_021ed434[pan]);
  int speed = settings[1];
  int tempo = speed == -1 ? 120 : 60 + 10 * speed;
  int pitch = ShiftLeft6(tempo, 0);
  int scale = GetTempoScaledValue(tempo, 0);
  NNS_SndPlayerSetTempoRatio((u8 *)&((Scene *)scene)->handles[track], scale);
  NNS_SndPlayerSetTrackPitch((u8 *)&((Scene *)scene)->handles[track], 65535, pitch);
}
