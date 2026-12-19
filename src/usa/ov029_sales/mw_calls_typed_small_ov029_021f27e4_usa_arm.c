/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampU16 ov029_021f27e4_usa_body
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

u16 * ClampU16(u16 *result, unsigned int a2, unsigned int a3)
{
  if ( (unsigned short)*result < a2 )
    *result = a2;
  if ( (unsigned short)*result > a3 )
    *result = a3;
  return result;
}
