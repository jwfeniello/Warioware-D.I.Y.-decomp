/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectControlIfChanged ov016_021e10e0_usa_typed
#define SelectEntryAndRefresh ov016_021e1140_usa_typed
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateScenePaletteButton target_021e37c4
#define DrawSelectedEntryMessage target_021e3aa0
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
extern void ActivateButtonAndPlaySound();
extern void UpdateScenePaletteButton();
extern void DrawSelectedEntryMessage();

void  SelectControlIfChanged(void *a1, void *a2)
{
  int v4; 

  v4 = *((unsigned char *)a2 + 188);
  if ( *((u32 *)a1 + 12725) != v4 )
  {
    UpdateScenePaletteButton(a1, v4);
    ActivateButtonAndPlaySound((int)a1, a2, (*(u32 *)0x21a2c90u), *((u32 *)a1 + 12722) == *((u32 *)a1 + 12724), 0);
  }
}

void  SelectEntryAndRefresh(void *a1, void *a2)
{
  int v4; 

  v4 = *((unsigned char *)a2 + 188);
  if ( *((u32 *)a1 + 12726) != v4 )
  {
    DrawSelectedEntryMessage(a1, v4);
    ActivateButtonAndPlaySound((int)a1, a2, (*(u32 *)0x21a2c90u), 0, 0);
  }
}

