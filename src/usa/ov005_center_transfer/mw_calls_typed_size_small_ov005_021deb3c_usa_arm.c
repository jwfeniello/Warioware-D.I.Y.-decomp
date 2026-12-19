/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseScreenTilemaps ov005_021deb3c_usa_call
#define HideStoreSprites ov005_021f46a4_usa_call
#define ShowWindowText ov005_021fcb2c_usa_call
#define SetControlVisibility target_0200ea20
#define SizePromptToText target_020388fc
#define ReleaseTileBuffer target_02008dec
#define ResetBackgroundLayers target_02009b20
#define SetWindowBoxPosition target_021fcbcc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ReleaseTileBuffer();
extern int ResetBackgroundLayers();
extern int SetControlVisibility();
extern int SizePromptToText();
extern int SetWindowBoxPosition();

int ReleaseScreenTilemaps()
{
  int v0;
  int i;

  v0 = 0x21a0ad0u;
  for ( i = 0; i < 8; ++i )
    ReleaseTileBuffer(v0 + 20 * i);
  return ResetBackgroundLayers(0x21a0ad0u);
}

int  HideStoreSprites(int a1)
{
  int i;
  int result;

  SetControlVisibility(a1 + 72436, 0);
  SetControlVisibility(a1 + 81484, 0);
  SetControlVisibility(a1 + 98572, 0);
  SetControlVisibility(a1 + 83172, 0);
  SetControlVisibility(a1 + 95412, 0);
  SetControlVisibility(a1 + 98940, 0);
  for ( i = 0; i < 24; ++i )
    result = SetControlVisibility(a1 + 72652 + 368 * i, 0);
  return result;
}

int  ShowWindowText(int a1, int a2, int a3, int a4)
{
  int result;

  if ( a3 != 0 )
    SizePromptToText(a1, a4, a2, 256, 1, 11, 12, 20);
  else
    SizePromptToText(a1, a4, a2, 256, 1, 11, 12, 0);
  *(u8 *)(a1 + 167212) = 0;
  result = SetControlVisibility(a1 + 165192, 1);
  if ( a3 != 0 )
    return SetWindowBoxPosition(a1, a3);
  return result;
}
