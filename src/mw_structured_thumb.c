/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

unsigned int  ov030_0222394c_usa_body(int a1, int a2)
{
  int v2;
  int v3;
  unsigned int result;

  v2 = a1 & a2;
  v3 = ~a2;
  result = ((a1 & v3) + 1) | v2;
  if ( result >= (v3 | (unsigned int)v2) )
    return v2 | 1;
  return result;
}
