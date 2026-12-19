/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitThreeSlotsInvalid main_020896ec_usa_call
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

int  InitThreeSlotsInvalid(int result)
{
  int i;

  for ( i = 0; i < 3; ++i )
    *(u32 *)(result + 4 * i) = -1;
  return result;
}
