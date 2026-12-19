/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayPreviewDrum ov002_021ecb58_usa_ghidra
#define GetTrackPitchForPitch target_020346b8
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define GetTempoRatioForPitch target_02034698
#define gShopPanByIndex target_021ed434
#define gShopVolumeByIndex target_021ed43c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define NNS_SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned char undefined;
extern s32 GetTrackPitchForPitch();
extern s32 NNS_SndArcPlayerStartSeqArcEx();
extern u16 GetTempoRatioForPitch();
extern u8 gShopPanByIndex[];   /* pan by index, {-64, -32, 0, 32, 64} */
extern u8 gShopVolumeByIndex[];   /* volume by index, {0, 32, 64, 96, 127} */
extern void NNS_SndPlayerSetVolume();
extern void NNS_SndPlayerSetTrackPitch();
extern void NNS_SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();

/* ShopScene.sound2EA5C, the drums' sound handle (wwdiy/shop.h). */
#define DRUM_HANDLE(scene) ((scene) + 0x2ea5c)
#define DRUM_ARCHIVE 6               /* sequence archive of the drum kits */
#define KIT_DRUMS 14                 /* MUSIC_DRUM_IDS of wwdiy/music.h */

/* Plays drum `drum` of `pattern` (MusicPattern, read as bytes) on sound
 * player `player` with the drum handle: sequence archive 6, sequence
 * drum_kit (0x10E) * 14 + drum, the rhythm track's volume (0x104) and pan
 * (0x109) from the tables, and the song's tempo (song byte 1; 120 bpm for
 * -1) as tempo ratio and pitch. */
void PlayPreviewDrum(undefined *scene,undefined *song,undefined *pattern,int player,int drum)

{
  byte pan;
  ushort scale;
  int pitch;
  int bpm;

  NNS_SndArcPlayerStartSeqArcEx((int)DRUM_HANDLE(scene),player,-1,-1,DRUM_ARCHIVE,(uint)(byte)pattern[0x10e] * KIT_DRUMS + drum);
  pan = pattern[0x109];
  NNS_SndPlayerSetVolume(DRUM_HANDLE(scene),(&(*(u8 *)gShopVolumeByIndex))[(byte)pattern[0x104]]);
  NNS_SndPlayerSetTrackPan(DRUM_HANDLE(scene),0xffff,(int)(char)(&(*(u8 *)gShopPanByIndex))[pan]);
  if ((byte)song[1] == 0xffffffff) {
    bpm = 0x78;
  }
  else {
    bpm = (uint)(byte)song[1] * 10 + 0x3c;
  }
  pitch = GetTrackPitchForPitch(bpm,0);
  scale = GetTempoRatioForPitch(bpm,0);
  NNS_SndPlayerSetTempoRatio(DRUM_HANDLE(scene),(uint)scale);
  NNS_SndPlayerSetTrackPitch(DRUM_HANDLE(scene),0xffff,pitch);
  return;
}
