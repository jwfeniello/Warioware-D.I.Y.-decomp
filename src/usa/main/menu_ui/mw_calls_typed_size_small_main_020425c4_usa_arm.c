/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetKeyboardButtonPositions main_020425c4_usa_call
#define ShowEditorCursorAt main_02044cb0_usa_call
#define ClampTextCursorRow main_02044d8c_usa_call
#define DrawCircleScanlineWindow main_02046620_usa_call
#define DrawTextRowGradient main_0204668c_usa_call
#define SetTextRowWindows main_02046700_usa_call
#define ClearMaskRows target_0204645c
#define SetMaskRowPair target_0204674c
#define LinearInterpolate target_0200c4b8
#define SetControlVisibility target_0200ea20
#define RestartSpriteImageAnimation target_02011910
#define FX_Sqrt target_0208f6f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LinearInterpolate();
extern int SetControlVisibility();
extern int RestartSpriteImageAnimation();
extern int ClearMaskRows();
extern int SetMaskRowPair();
extern int FX_Sqrt();

int  SetKeyboardButtonPositions(int a1, int a2, int a3, int a4)
{
  int result;

  if ( a2 != 0 )
  {
    *(u16 *)(a2 + 20) = 128;
    result = 84;
    *(u16 *)(a2 + 22) = 84;
  }
  if ( a3 != 0 )
  {
    *(u16 *)(a3 + 20) = 144;
    result = 84;
    *(u16 *)(a3 + 22) = 84;
  }
  if ( a4 != 0 )
  {
    *(u16 *)(a4 + 20) = 153;
    *(u16 *)(a4 + 22) = 84;
    return 84;
  }
  return result;
}

int  ShowEditorCursorAt(int a1, short a2, short a3)
{
  int i;
  int result;

  *(u16 *)(a1 + 3668) = a2;
  *(u16 *)(a1 + 3670) = a3;
  SetControlVisibility(a1 + 3648, 1);
  for ( i = 0; i < 3; ++i )
    result = RestartSpriteImageAnimation(a1 + 3864 + 368 * i);
  return result;
}

short * ClampTextCursorRow(int a1)
{
  short *result;
  int v2;

  result = (short *)(a1 + 4864);
  v2 = result[125];
  if ( result[126] > v2 )
  {
    result[126] = v2;
    result[127] += 13;
  }
  return result;
}

int  DrawCircleScanlineWindow(int a1, int a2, int a3, int a4)
{
  int result;
  int i;
  int v10;

  result = ClearMaskRows(a1);
  for ( i = 0; i < a4; ++i )
  {
    v10 = FX_Sqrt((a4 * a4 - i * i) << 12);
    result = SetMaskRowPair(a1, i, a2, a3, (16 * (v10 + ((unsigned int)(v10 >> 11) >> 20))) >> 16);
  }
  return result;
}

int  DrawTextRowGradient(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;
  int i;
  unsigned short v11;

  result = ClearMaskRows(a1);
  for ( i = 0; i < a5; ++i )
  {
    v11 = LinearInterpolate(i, 0, a5, a4, 1);
    result = SetMaskRowPair(a1, i, a2, a3, v11);
  }
  return result;
}

int  SetTextRowWindows(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;
  int i;

  result = ClearMaskRows(a1);
  for ( i = 0; i < a5; ++i )
    result = SetMaskRowPair(a1, i, a2, a3, a4);
  return result;
}
