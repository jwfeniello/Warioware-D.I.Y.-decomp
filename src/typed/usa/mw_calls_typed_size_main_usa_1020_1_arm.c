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
typedef unsigned short u16;
typedef unsigned char u8;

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

