/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

int  main_0202a434_usa_body(int result, int a2, int a3, short a4)
{
  if ( a2 == 0 )
  {
    result += 2 * a3 + 2304;
    *(u16 *)(result + 2) = a4;
  }
  return result;
}
