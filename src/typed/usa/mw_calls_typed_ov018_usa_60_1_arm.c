/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideScoreControlsWhileBusy ov018_021eb444_usa_typed
#define SetControlVisibility target_0200ea20
#define IsSoundSlotEnabled target_021ec084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int IsSoundSlotEnabled();
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void SetEntryAnimation();
extern void SetMusicSettingSpriteFrame107();
extern void SetMusicSettingSpriteFrame10C();

void  HideScoreControlsWhileBusy(void *a1)
{
  if ( IsSoundSlotEnabled() != 0 )
  {
    SetControlVisibility((char *)a1 + 9708, 0);
    SetControlVisibility((char *)a1 + 15932, 0);
    SetControlVisibility((char *)a1 + 14828, 0);
    SetControlVisibility((char *)a1 + 15196, 0);
    SetEntryAnimation((char *)a1 + 13724, 0, 1);
    SetMusicSettingSpriteFrame107(a1, 1);
    SetMusicSettingSpriteFrame10C(a1, 1);
    *((u32 *)a1 + 3492) = 0;
    *((u32 *)a1 + 3584) = 0;
    *((u32 *)a1 + 3676) = 0;
    SetSpriteAnimationIndex((char *)a1 + 44444, -1);
    SetControlVisibility((char *)a1 + 44612, 0);
  }
}

