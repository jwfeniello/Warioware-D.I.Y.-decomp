/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetBackgroundLayers main_02009b20_usa_call
#define DestroyControlArray8 main_02009b64_usa_call
#define SkipTextControlCode main_0200ba60_usa_call
#define AllocateTileBuffer target_02008d08
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int AllocateTileBuffer();
extern int ReleaseTileBuffer();

int  ResetBackgroundLayers(int a1)
{
  int i;
  int v3;
  int result;

  for ( i = 0; i < 8; ++i )
  {
    v3 = a1 + 20 * i;
    *(u16 *)(v3 + 14) = 0;
    result = AllocateTileBuffer(v3, 1);
    *(u8 *)(v3 + 16) = 0;
  }
  return result;
}

int  DestroyControlArray8(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 8; ++i )
    result = ReleaseTileBuffer(a1 + 20 * i);
  return result;
}

int  SkipTextControlCode(int result, int a2)
{
  if ( result == 26 )
  {
    result = *(u32 *)(a2 + 16) + **(unsigned char **)(a2 + 16) - 1;
    *(u32 *)(a2 + 16) = result;
  }
  return result;
}
