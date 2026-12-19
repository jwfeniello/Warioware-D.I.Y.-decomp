typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

int  main_02083ca4_usa_call(int a1, int a2)
{
  while ( a2 != 0 && *(u16 *)(a1 + 2 * a2 - 2) == 0 )
    --a2;
  return a2;
}
