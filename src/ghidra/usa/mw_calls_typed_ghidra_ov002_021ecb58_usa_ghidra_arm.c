/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuMusicTrackParams ov002_021ecb58_usa_ghidra
#define ShiftLeft6 target_020346b8
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define GetTempoScaledValue target_02034698
#define UpdateSceneActorSprite target_021ed43c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
extern s32 ShiftLeft6();
extern s32 NNS_SndArcPlayerStartSeqArcEx();
extern u16 GetTempoScaledValue();
extern u8 target_021ed434[];
extern u8 UpdateSceneActorSprite[];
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
  NNS_SndPlayerSetVolume(arg0 + 0x2ea5c,(&(*(u8 *)UpdateSceneActorSprite))[(byte)arg2[0x104]]);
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

