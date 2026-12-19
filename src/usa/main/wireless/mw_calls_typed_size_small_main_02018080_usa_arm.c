/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRingBufferEntry main_02018080_usa_call
#define ClearChannelSlots main_0201abac_usa_call
#define MarkChannelActiveBits main_0201cfc8_usa_call
#define ClearChannelFlags main_0201ea50_usa_call
#define ClearChannelCounters main_0201ea74_usa_call
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

int  GetRingBufferEntry(int a1, int a2)
{
  int i;

  for ( i = *(u32 *)(a1 + 36) - 1 - a2; i < 0; i += 32 )
    ;
  return a1 + i;
}

int  ClearChannelSlots(int result)
{
  unsigned int i;
  int v2;

  for ( i = 0; i < 0x10; ++i )
  {
    v2 = result + 12 * i + 4096;
    *(u32 *)(v2 + 1316) = 0;
  }
  return result;
}

int  MarkChannelActiveBits(int result, int a2)
{
  unsigned int i;
  int v3;

  for ( i = 0; i < 0x10; ++i )
  {
    v3 = *(u32 *)(result + 4 * i + 5844);
    if ( v3 != 0 && a2 == *(u32 *)(v3 + 44) )
      *(u32 *)(v3 + 36) |= 1 << a2;
  }
  return result;
}

int  ClearChannelFlags(int result)
{
  unsigned int i;
  int v2;

  for ( i = 0; i < 0x18; ++i )
  {
    v2 = result + i + 4096;
    *(u8 *)(v2 + 3192) = 0;
  }
  return result;
}

int  ClearChannelCounters(int a1)
{
  int i;
  int v2;
  int result;

  for ( i = 0; i < 4; ++i )
  {
    v2 = a1 + 196 * i;
    *(u16 *)(v2 + 7508) = 0;
    *(u16 *)(v2 + 8292) = 0;
  }
  result = a1 + 8960;
  *(u16 *)(result + 116) = 0;
  return result;
}
