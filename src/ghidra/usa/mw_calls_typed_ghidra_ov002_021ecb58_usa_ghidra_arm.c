/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuMusicTrackParams ov002_021ecb58_usa_ghidra
#define ShiftLeft6 target_020346b8
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define GetTempoScaledValue target_02034698
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined;
extern s32 ShiftLeft6();
extern s32 NNS_SndArcPlayerStartSeqArcEx();
extern u16 GetTempoScaledValue();
extern u8 target_021ed434[];
extern u8 target_021ed43c[];
extern void NNS_SndPlayerSetVolume();
extern void NNS_SndPlayerSetTrackPitch();
extern void SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();

void UpdateMenuMusicTrackParams(undefined *arg0,undefined *arg1,undefined *arg2,int arg3,int arg4)

{
  byte bVar1;
  ushort uVar2;
  int arg2_00;
  int arg0_00;
  
  NNS_SndArcPlayerStartSeqArcEx((int)(arg0 + 0x2ea5c),arg3,-1,-1,6,(uint)(byte)arg2[0x10e] * 0xe + arg4);
  bVar1 = arg2[0x109];
  NNS_SndPlayerSetVolume(arg0 + 0x2ea5c,(&(*(u8 *)target_021ed43c))[(byte)arg2[0x104]]);
  SndPlayerSetTrackPan(arg0 + 0x2ea5c,0xffff,(int)(char)(&(*(u8 *)target_021ed434))[bVar1]);
  if ((byte)arg1[1] == 0xffffffff) {
    arg0_00 = 0x78;
  }
  else {
    arg0_00 = (uint)(byte)arg1[1] * 10 + 0x3c;
  }
  arg2_00 = ShiftLeft6(arg0_00,0);
  uVar2 = GetTempoScaledValue(arg0_00,0);
  NNS_SndPlayerSetTempoRatio(arg0 + 0x2ea5c,(uint)uVar2);
  NNS_SndPlayerSetTrackPitch(arg0 + 0x2ea5c,0xffff,arg2_00);
  return;
}

