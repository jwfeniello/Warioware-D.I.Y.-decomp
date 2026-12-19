/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadAnimationBankFile main_0200b360_usa_call
#define LoadAnimationBankFromMemory main_0200b3cc_usa_call
#define DrawCenteredTaggedText main_0200bea0_usa_call
#define FreeTextStringBuffer main_0200c05c_usa_call
#define SetMessageArg main_0200c250_usa
#define DestructAndReturnSelf_0200c288 main_0200c288_usa_call
#define ReloadMessageBank main_0200c29c_usa_call
#define FreeAllMessageBanks main_0200c2b8_usa_call
#define StartInterpolationReversed main_0200c558_usa_call
#define ConstructAnimation main_0200ccd0_usa_call
#define ClearWordTriple_0200ccf0 main_0200ccf0_usa
#define DestroyMemberAt20 main_0200cd04_usa_call
#define CopyWidgetVectorEntry main_0200d6f4_usa_body
#define DoNothing_0200e060 main_0200e060_usa_call
#define CallVirtual08B main_0200e064_usa_call
#define GetTouchOffsetX main_0200e268_usa_call
#define GetTouchOffsetY main_0200e290_usa_call
#define AdvanceAnimationIfActive main_0200e344_usa_call
#define ResetAnimationIfActive main_0200e460_usa_call
#define JumpObjectMotionForward main_0200e4a4_usa_call
#define SetMotionOffset main_0200e560_usa
#define GetAbsoluteX main_0200eed4_usa_body
#define GetAbsoluteY main_0200eeec_usa_body
#define PlaceDisplayObject main_0200ef44_usa_call
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define GetTouchPosition target_020059b4
#define CallFindBlockABNKAndInit target_02088218
#define MI_UncompressLZ8 target_02095860
#define LoadFile target_02001304
#define GetTextMaxLineWidth target_0200b738
#define DrawOrientedTaggedText target_0200bf04
#define LoadMessageBank target_0200c2e0
#define FreeMessageBank target_0200c390
#define InterpolateQuadratic target_0200c4e8
#define InitAnimationTrack target_0200cd1c
#define AdvanceKeyframes target_0200cdc4
#define AdvanceTrackToMidpoint target_0200d420
#define ClearMotion target_0200d814
#define DestroyVectorStorage_0200db3c target_0200db3c
#define JumpObjectMotionToEnd target_0200e360
#define MemCopy32 target_020955c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LoadFile();
extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int GetTouchPosition();
extern int GetTextMaxLineWidth();
extern int DrawOrientedTaggedText();
extern int target_0200c2b8();
extern int LoadMessageBank();
extern int FreeMessageBank();
extern int InterpolateQuadratic();
extern int target_0200ccf0();
extern int InitAnimationTrack();
extern int AdvanceKeyframes();
extern int AdvanceTrackToMidpoint();
extern int ClearMotion();
extern int DestroyVectorStorage_0200db3c();
extern int JumpObjectMotionToEnd();
extern int target_0200e560();
extern int CallFindBlockABNKAndInit();
extern int MemCopy32();
extern int MI_UncompressLZ8();

int  LoadAnimationBankFile(int a1, int a2, int a3)
{
  u32 *v5;
  int v6;
  int v7;

  v5 = (u32 *)LoadFile(a2, 0);
  v6 = (int)v5;
  if ( a3 != 0 )
  {
    v7 = AllocWithFlags(*v5 >> 8, 0);
    MI_UncompressLZ8(v6, v7);
    if ( v6 != 0 )
      FreeHeapLocked(v6);
    v6 = v7;
  }
  CallFindBlockABNKAndInit(v6, a1);
  return v6;
}

int  LoadAnimationBankFromMemory(int a1, u32 *a2, int a3)
{
  int v5;
  unsigned int v6;

  if ( a3 != 0 )
  {
    v5 = AllocWithFlags(*a2 >> 8, 0);
    MI_UncompressLZ8(a2, v5);
  }
  else
  {
    v6 = a2[2];
    v5 = AllocWithFlags(v6, 0);
    MemCopy32(a2, v5, v6);
  }
  CallFindBlockABNKAndInit(v5, a1);
  return v5;
}

int  DrawCenteredTaggedText(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  int v10;

  v10 = a2 - GetTextMaxLineWidth(*(u32 *)(a1 + 4), *(u32 *)(a1 + 8), a5) / 2;
  DrawOrientedTaggedText(a1, v10, a3, a4, a5, a6, a7);
  return v10;
}

int  FreeTextStringBuffer(int a1)
{
  int v2;

  v2 = *(u32 *)(a1 + 4);
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    *(u32 *)(a1 + 4) = 0;
  }
  return a1;
}

u32 SetMessageArg(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)((arg0 + (arg1 << 2)) + 8u) = arg2;
    return (arg0 + (arg1 << 2));
}

int  DestructAndReturnSelf_0200c288(int a1)
{
  target_0200c2b8();
  return a1;
}

int  ReloadMessageBank(int a1)
{
  target_0200c2b8();
  return LoadMessageBank(a1, 0);
}

int  FreeAllMessageBanks(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 61; ++i )
    result = FreeMessageBank(a1, i);
  return result;
}

int  StartInterpolationReversed(int a1, int a2, int a3, int a4, int a5)
{
  return InterpolateQuadratic(a3 - (a1 - a2), a2, a3, a5, a4);
}

int  ConstructAnimation(int a1)
{
  target_0200ccf0(a1 + 32);
  InitAnimationTrack(a1);
  return a1;
}

void ClearWordTriple_0200ccf0(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

int  DestroyMemberAt20(int a1)
{
  DestroyVectorStorage_0200db3c(a1 + 32);
  return a1;
}

void CopyWidgetVectorEntry(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u16 *)arg1;
    *(volatile u16 *)arg0 = v0;
    u32 v2 = *(volatile s16 *)(arg1 + 2u);
    *(volatile u16 *)(arg0 + 2u) = v2;
    u32 v4 = *(volatile s16 *)(arg1 + 4u);
    *(volatile u16 *)(arg0 + 4u) = v4;
    u32 v6 = *(volatile s16 *)(arg1 + 6u);
    *(volatile u16 *)(arg0 + 6u) = v6;
    u32 v8 = *(volatile s16 *)(arg1 + 8u);
    *(volatile u16 *)(arg0 + 8u) = v8;
    u32 v10 = *(volatile u8 *)(arg1 + 0xau);
    *(volatile u8 *)(arg0 + 0xau) = v10;
    u32 v12 = *(volatile u8 *)(arg1 + 0xbu);
    *(volatile u8 *)(arg0 + 0xbu) = v12;
}

void DoNothing_0200e060(void)
{
}

int  CallVirtual08B(int a1)
{
  return (*(int ( **)(int))(*(u32 *)a1 + 8))(a1);
}

int  GetTouchOffsetX(int a1)
{
  short v1;

  v1 = *(u16 *)(a1 + 16);
  return (short)(*(u16 *)GetTouchPosition(0x20c97d8u) - v1);
}

int  GetTouchOffsetY(int a1)
{
  short v1;

  v1 = *(u16 *)(a1 + 18);
  return (short)(*((u16 *)GetTouchPosition(0x20c97d8u) + 1) - v1);
}

unsigned int  AdvanceAnimationIfActive(unsigned int result, int a2)
{
  if ( *(u32 *)(result + 72) != 0 )
    return AdvanceKeyframes(result + 36, a2);
  return result;
}

int  ResetAnimationIfActive(int result)
{
  if ( *(u32 *)(result + 72) != 0 )
    return AdvanceTrackToMidpoint(result + 36);
  return result;
}

unsigned int  JumpObjectMotionForward(unsigned int result)
{
  if ( *(u32 *)(result + 72) != 0 )
  {
    *(u8 *)(result + 44) &= ~1u;
    return JumpObjectMotionToEnd(result);
  }
  return result;
}

void SetMotionOffset(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x38u) = arg1;
    *(volatile u16 *)(arg0 + 0x3au) = arg2;
}

u32 GetAbsoluteX(u32 arg0)
{
    u32 v0 = *(volatile s16 *)(arg0 + 0x14u);
    u32 v1 = *(volatile s16 *)(arg0 + 0x38u);
    return ((s32)((v0 + v1) << 16) >> 16);
}

u32 GetAbsoluteY(u32 arg0)
{
    u32 v0 = *(volatile s16 *)(arg0 + 0x16u);
    u32 v1 = *(volatile s16 *)(arg0 + 0x3au);
    return ((s32)((v0 + v1) << 16) >> 16);
}

int  PlaceDisplayObject(int a1, int a2, int a3, int a4)
{
  short v5;
  short v6;

  v5 = a2;
  v6 = a3;
  ClearMotion(a1 + 36, a2, a3, a4);
  *(u16 *)(a1 + 20) = v5;
  *(u16 *)(a1 + 22) = v6;
  return target_0200e560(a1, 0, 0);
}
