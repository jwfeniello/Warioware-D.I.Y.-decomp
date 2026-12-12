/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToEditorMainState ov019_021efe10_usa_typed
#define SetAnimationActive target_0200ee2c
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define AdvanceSequenceCounter target_02001c50
#define ApplySpriteIfEnabled target_02005b84
#define RebuildObjectAnimationTiles target_020343ac
#define HideEditorPanelWithMotion target_02039864
#define RefreshEditorObjectToolbar target_021fd5b0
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
extern int CheckFileExistsWhenIdle();
extern int IsSceneEnabled();
extern void AdvanceSequenceCounter();
extern void ApplySpriteIfEnabled();
extern void SetAnimationActive();
extern void RebuildObjectAnimationTiles();
extern void HideEditorPanelWithMotion();
extern void RefreshEditorObjectToolbar();

void  ReturnToEditorMainState(void *a1)
{
  *((u32 *)a1 + 44493) = 0;
  AdvanceSequenceCounter((char *)a1 + 177968, 0);
  *((u8 *)a1 + 88) &= ~0x80u;
  RefreshEditorObjectToolbar(a1, 0, 0, 0);
  RebuildObjectAnimationTiles((char *)a1 + 383872);
  HideEditorPanelWithMotion(a1);
  CheckFileExistsWhenIdle(((void *)0x20CA010u), 30);
  if ( IsSceneEnabled() != 0 )
    ApplySpriteIfEnabled((int)a1 + 10728, 360);
  SetAnimationActive((char *)a1 + 12792, 1);
  SetAnimationActive((char *)a1 + 21256, 0);
  SetAnimationActive((char *)a1 + 21624, 0);
}

