/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckAndResetState main_02025d84_usa_call
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

int  CheckAndResetState(int a1, int a2)
{
  if ( a2 == 0 )
    return 1;
  *(u32 *)(a1 + 4080) = 0;
  *(u8 *)(a1 + 4084) = 1;
  return 0;
}
