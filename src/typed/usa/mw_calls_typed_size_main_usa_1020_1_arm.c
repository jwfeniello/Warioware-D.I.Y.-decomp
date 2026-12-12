/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCircleTextRowWindows main_0204647c_usa_typed
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetupTextRowWindows target_0204656c
#define DrawCircleScanlineWindow target_02046620
#define DrawTextRowGradient target_0204668c
#define SetTextRowWindows target_02046700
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
extern short GetAbsoluteX();
extern short GetAbsoluteY();
extern void SetupTextRowWindows();
extern void DrawCircleScanlineWindow();
extern void DrawTextRowGradient();
extern void SetTextRowWindows();

void  DrawCircleTextRowWindows(void *a1)
{
  int v2; 
  int v3; 
  int v4; 
  int v5; 
  int v6; 
  int v7; 
  int v8; 
  int v9; 

  switch ( *((u8 *)a1 + 202) )
  {
    case 0:
      v2 = GetAbsoluteX(a1);
      v3 = GetAbsoluteY(a1);
      SetupTextRowWindows(a1, v2, v3, *((u16 *)a1 + 13), *((u16 *)a1 + 14), *((u16 *)a1 + 102));
      break;
    case 1:
      v4 = GetAbsoluteX(a1);
      v5 = GetAbsoluteY(a1);
      DrawCircleScanlineWindow(a1, v4, v5, *((unsigned short *)a1 + 102));
      break;
    case 2:
      v6 = GetAbsoluteX(a1);
      v7 = GetAbsoluteY(a1);
      DrawTextRowGradient(a1, v6, v7, *((unsigned short *)a1 + 13), *((u16 *)a1 + 14));
      break;
    case 3:
      v8 = GetAbsoluteX(a1);
      v9 = GetAbsoluteY(a1);
      SetTextRowWindows(a1, v8, v9, *((unsigned short *)a1 + 13), *((u16 *)a1 + 14));
      break;
    default:
      return;
  }
}

