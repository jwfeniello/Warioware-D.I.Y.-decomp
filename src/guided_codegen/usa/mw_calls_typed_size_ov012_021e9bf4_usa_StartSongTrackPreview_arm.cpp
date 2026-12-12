/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSongTrackPreview ov012_021e9bf4_usa_StartSongTrackPreview
#define GetMusicTrackParam2 target_02031580
#define GetMusicTrackParam0 target_02031560
#define GetMusicTrackParam1 target_02031570
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
extern u8 target_021ea1d0[], target_021cad24[];
extern signed char target_021ea1c8[];
int GetMusicTrackParam2(u8 *, int), GetMusicTrackParam0(u8 *, int),
    GetMusicTrackParam1(u8 *, int);
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SndPlayerSetTrackPan(u8 *, int, int);
}

extern "C" void StartSongTrackPreview(u8 *scene, int bank,
                                                         int track, int base) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int note = GetMusicTrackParam2(*owner, track);
  u8 *handle = scene + 0x286c + track * 8;
  NNS_SndArcPlayerStartSeqArcEx(handle, bank, -1, -1, note / 8, base + (note % 8) * 25);
  NNS_SndPlayerSetVolume(handle, target_021ea1d0[GetMusicTrackParam0(*owner, track)]);
  SndPlayerSetTrackPan(handle, 65535,
                  target_021ea1c8[GetMusicTrackParam1(*owner, track)]);
}
