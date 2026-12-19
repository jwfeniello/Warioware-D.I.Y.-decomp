typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_01ff8364();
extern int target_0200136c();
extern int target_02001cf0();
extern int target_020027ec();
extern int target_02005c24();
extern int target_02005c44();
extern int target_02005f08();
extern int target_020060ec();
extern int target_02006268();
extern int target_0200757c();
extern int target_020077cc();
extern int target_02007a34();
extern int target_02007a60();
extern int target_02007a8c();
extern int target_02008da8();
extern int target_02008e8c();
extern int target_02009420();
extern int target_02009810();
extern int target_02009bc0();
extern int target_0200ab0c();
extern int target_0200bf40();
extern int target_0200bfa4();
extern int target_0200c46c();
extern int target_0200c594();
extern int target_0200d838();
extern int target_0200d8f0();
extern int target_0200e580();
extern int target_0200eafc();
extern int target_0200ef08();
extern int target_0200f160();
extern int target_020119ec();
extern int target_0202af70();
extern int target_0202df08();
extern int target_0202e1b0();
extern int target_0202e80c();
extern int target_0202eed4();
extern int target_02031484();
extern int target_02031628();
extern int target_02031f78();
extern int target_02039428();
extern int target_020397cc();
extern int target_0203a8e0();
extern int target_02047080();
extern int target_02047370();
extern int target_0208cb9c();
extern int target_0208e7c8();
extern int target_0208e7e0();
extern int target_0208fc70();
extern int target_0209031c();
extern int target_02093d64();
extern int target_02094100();
extern int target_02094a4c();
extern int target_020958b0();
extern int target_021ee39c();
extern int target_021ee4c4();
extern int target_021fdea8();
extern int target_022075c4();

int  main_02005dfc_eur_call(int a1)
{
  int v2;
  int i;
  int v4;
  int result;
  u32 *v6;

  target_0208cb9c();
  v2 = target_02006268(a1);
  target_0208fc70(v2);
  target_02005f08(a1);
  for ( i = 0; i < 3; ++i )
  {
    v4 = a1 + 4 * i;
    result = *(u32 *)(v4 + 872496);
    v6 = (u32 *)(v4 + 872496);
    if ( result != 0 )
    {
      target_0208e7e0();
      result = target_0208e7c8(*v6);
      *v6 = 0;
    }
  }
  return result;
}

int  main_02006f68_eur_call(int result, int a2, int a3, int a4)
{
  u32 *v4;

  v4 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    target_020077cc();
    *v4 = a3;
    v4[1] = a2;
    v4[2] = a4;
    target_02093d64(v4 + 3, 0x2006ce4u, v4, v4 + 1075, 4096, 19);
    return target_02094100(v4 + 3);
  }
  return result;
}

int  main_02007228_eur_call(int result, int a2, int a3)
{
  u32 *v3;

  v3 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    target_020077cc();
    *v3 = 0;
    v3[1] = a2;
    v3[2] = a3;
    target_02093d64(v3 + 3, 0x2006d10u, v3, v3 + 1075, 4096, 19);
    return target_02094100(v3 + 3);
  }
  return result;
}

int  main_0200757c_eur_call(int result, int a2, int a3, int a4)
{
  u32 *v4;

  v4 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    target_020077cc();
    *v4 = a3;
    v4[1] = a2;
    v4[2] = a4;
    target_02093d64(v4 + 3, 0x2006cb8u, v4, v4 + 1075, 4096, 19);
    return target_02094100(v4 + 3);
  }
  return result;
}

int  main_02007e80_eur_call(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 7; ++i )
  {
    target_02007a34(a1 + 12 * i, 256);
    result = target_02007a8c(a1 + 12 * i, 0);
  }
  return result;
}

int  main_02007ec4_eur_call(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 7; ++i )
    result = target_02007a60(a1 + 12 * i);
  return result;
}

int  main_02009bc0_eur_call(int a1)
{
  int i;
  int v3;
  int result;

  for ( i = 0; i < 8; ++i )
  {
    v3 = a1 + 20 * i;
    *(u16 *)(v3 + 14) = 0;
    result = target_02008da8(v3, 1);
    *(u8 *)(v3 + 16) = 0;
  }
  return result;
}

int  main_02009c04_eur_call(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 8; ++i )
    result = target_02008e8c(a1 + 20 * i);
  return result;
}

int  main_0200c074_eur_call(int a1, int a2, int a3, int a4, int a5, int a6, int a7, char a8)
{
  if ( a8 != 0 )
    return target_0200bf40(a1, a2, a3, a4, a5, a6, a7);
  target_0200bfa4(a1, a2, a3, a4, a5, a6, a7);
  return a2;
}

int  main_020292e4_eur_call(int a1)
{
  int i;
  u8 v4[8];

  target_020958b0(v4);
  for ( i = 0; i < 6; ++i )
  {
    if ( v4[i] != *(u8 *)(a1 + i + 11640) )
      return 0;
  }
  return 1;
}

int  main_0202cdd8_eur_call(int a1)
{
  int i;
  int v3;

  for ( i = 0; i < 3; ++i )
  {
    v3 = a1 + 182 * i + 1792;
    *(u16 *)(v3 + 148) = 0;
  }
  ++*(u32 *)(a1 + 20);
  *(u32 *)a1 = 14;
  target_020958b0(a1 + 11640);
  *(u32 *)(a1 + 16) = 0;
  *(u32 *)(a1 + 16) = target_0202df08(a1, 12288);
  target_02094a4c(a1, 12288);
  target_0200757c((int)0x21a0620u, 12288 * *(u32 *)(a1 + 166660), a1, 12288);
  *(u8 *)(a1 + 166664) = 0;
  return a1 + 163840;
}

int  main_0202e908_eur_call(int a1)
{
  int i;
  unsigned int v3;

  for ( i = 0; i < 6; ++i )
  {
    v3 = target_0202e1b0(a1 + 8 * i, 0, 4);
    if ( target_0202e80c(v3, 0, 6u) == 0 )
      break;
  }
  return i;
}

int  main_0202ee90_eur_call(int a1, int a2)
{
  int i;

  for ( i = 0; i < 6; ++i )
  {
    if ( target_0202eed4(a1, a2, i) != 0 )
      return 1;
  }
  return 0;
}

int  main_0202f884_eur_call(int a1, int a2)
{
  if ( target_02031628() != 0 )
    return 0;
  *(u8 *)(a1 + a2 + 63104) = 0;
  return 1;
}

int  main_02031a70_eur_call(int a1, int a2)
{
  int i;

  for ( i = 0; i < 4; ++i )
  {
    if ( target_02031f78(a1, a2, i) != 0 )
      return i;
  }
  return -1;
}

int  main_02031b0c_eur_call(int a1, unsigned int a2)
{
  if ( target_02031484(a1, a2) )
    return *(unsigned char *)(a1 + 136 * a2 + 45316);
  else
    return 0;
}

int  main_020458d4_eur_call(int a1, short a2, short a3)
{
  int i;
  int result;

  *(u16 *)(a1 + 3668) = a2;
  *(u16 *)(a1 + 3670) = a3;
  target_0200eafc(a1 + 3648, 1);
  for ( i = 0; i < 3; ++i )
    result = target_020119ec(a1 + 3864 + 368 * i);
  return result;
}

int  main_02047244_eur_call(int a1, int a2, int a3, int a4)
{
  int result;
  int i;
  int v10;

  result = target_02047080(a1);
  for ( i = 0; i < a4; ++i )
  {
    v10 = target_0209031c((a4 * a4 - i * i) << 12);
    result = target_02047370(a1, i, a2, a3, (16 * (v10 + ((unsigned int)(v10 >> 11) >> 20))) >> 16);
  }
  return result;
}

int  main_020472b0_eur_call(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;
  int i;
  unsigned short v11;

  result = target_02047080(a1);
  for ( i = 0; i < a5; ++i )
  {
    v11 = target_0200c594(i, 0, a5, a4, 1);
    result = target_02047370(a1, i, a2, a3, v11);
  }
  return result;
}

int  main_02047324_eur_call(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;
  int i;

  result = target_02047080(a1);
  for ( i = 0; i < a5; ++i )
    result = target_02047370(a1, i, a2, a3, a4);
  return result;
}

int  ov002_021e7304_eur_call(int a1, int a2, int a3)
{
  target_0200d8f0(a2 + 36);
  if ( a3 != 0 )
  {
    target_0200d838(a2 + 36, 0, -1, -64, 0, 4);
    return target_0200d838(a2 + 36, 8, -1, 0, 0, 0);
  }
  else
  {
    target_0200d838(a2 + 36, 0, -1, *(short *)(a2 + 56), 0, 2);
    return target_0200d838(a2 + 36, 8, -1, -64, 0, 0);
  }
}

int  ov002_021ea48c_eur_call(int a1, int a2)
{
  int v2;
  int i;

  v2 = 0x21a3a24u + 6 * a2;
  for ( i = 0; i < 3; ++i )
  {
    if ( *(u16 *)(v2 + 2 * i + 10904) != 0 )
      return 1;
  }
  return 0;
}

int  ov004_021df3b0_eur_call(int a1)
{
  int i;
  int j;
  int k;
  int result;

  for ( i = 0; i < 2; ++i )
    target_01ff8364(a1 + 40 * i);
  for ( j = 0; j < 40; ++j )
    target_01ff8364(a1 + 80 + 40 * j);
  for ( k = 0; k < 8; ++k )
    target_01ff8364(a1 + 1680 + 40 * k);
  target_01ff8364(a1 + 2000);
  result = *(u32 *)(a1 + 2244);
  if ( result != 0 )
  {
    target_020027ec();
    *(u32 *)(a1 + 2244) = 0;
    return 0;
  }
  return result;
}

int  ov004_021e44e4_eur_call(int a1)
{
  int v1;
  int v2;
  int result;

  v1 = 0;
  v2 = 0x21a3a24u;
  do
  {
    result = target_0202af70(v2, 0, v1);
    switch ( result )
    {
      case 0:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 0;
        break;
      case 1:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 1;
        break;
      case 2:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 2;
        break;
      case 3:
        result = a1 + 4 * v1 + 0x2000;
        *(u32 *)(a1 + 4 * v1 + 11188) = 3;
        break;
      default:
        break;
    }
    ++v1;
  }
  while ( v1 < 32 );
  return result;
}

int ov005_021df83c_eur_call()
{
  int v0;
  int i;

  v0 = 0x21a17d0u;
  for ( i = 0; i < 8; ++i )
    target_02008e8c(v0 + 20 * i);
  return target_02009bc0(0x21a17d0u);
}

int  ov005_021f57d4_eur_call(int a1)
{
  int i;
  int result;

  target_0200eafc(a1 + 72436, 0);
  target_0200eafc(a1 + 81484, 0);
  target_0200eafc(a1 + 101516, 0);
  target_0200eafc(a1 + 83172, 0);
  target_0200eafc(a1 + 98356, 0);
  target_0200eafc(a1 + 101884, 0);
  for ( i = 0; i < 24; ++i )
    result = target_0200eafc(a1 + 72652 + 368 * i, 0);
  return result;
}

int  ov005_021fde08_eur_call(int a1, int a2, int a3, int a4)
{
  int result;

  if ( a3 != 0 )
    target_02039428(a1, a4, a2, 256, 1, 11, 12, 20);
  else
    target_02039428(a1, a4, a2, 256, 1, 11, 12, 0);
  *(u8 *)(a1 + 170156) = 0;
  result = target_0200eafc(a1 + 168136, 1);
  if ( a3 != 0 )
    return target_021fdea8(a1, a3);
  return result;
}

int  ov018_021f36f4_eur_call(int a1, int a2)
{
  int result;
  int v4;

  result = a1 + 0x20000;
  v4 = *(unsigned char *)(a2 + 188) - 6;
  if ( *(u32 *)(result + 2544) != v4 )
  {
    *(u32 *)(result + 2544) = v4;
    target_0200f160(a1 + 107108, *(short *)(a2 + 20), *(short *)(a2 + 22), 8, 4);
    return target_02005c44(a1 + 9632, 14);
  }
  return result;
}

int  ov019_021f09d8_eur_call(int a1)
{
  int v2;
  int v3;
  int v4;
  int result;

  *(u32 *)(a1 + 177972) = 2;
  target_02001cf0(a1 + 177968, 0);
  *(u8 *)(a1 + 88) &= ~0x80u;
  target_0200eafc(a1 + 136824, 1);
  v2 = target_022075c4(a1);
  v3 = target_0200c46c(0x21a3460u, v2 + 1310858);
  target_020397cc(a1, a1 + 9512, v3);
  target_0200ef08(a1 + 12056, 1);
  target_0200e580(a1 + 12792);
  target_0200ef08(a1 + 21256, 1);
  target_0200ef08(a1 + 21624, 1);
  target_0200136c(0x2210370u);
  target_02009420(0x21a17d0u, 0x2210534u, 0, 0);
  target_02009810(0x21a180cu, 3, 4, 481, 32, 5);
  v4 = target_020060ec(0x20cad10u, 32);
  result = target_0203a8e0(v4);
  if ( result != 0 )
    return target_02005c24(a1 + 10728, 0x16eu);
  return result;
}

int  ov031_021ec1c0_eur_call(int a1, int a2)
{
  int v2;
  int i;
  int j;
  int result;
  int v7;
  int v8;

  v2 = a2 >> 12;
  for ( i = a2 >> 12; i > 60; i -= 60 )
    ;
  target_021ee4c4(a1, i, (int *)0x21eeed4u, 6);
  for ( j = v2; j > 64; j -= 60 )
    ;
  result = target_021ee39c(a1, j, (int *)0x21ef408u, 13);
  if ( v2 > 18 )
  {
    v7 = 0x44ea8u;
    v8 = 0x44ea8u + 180;
    *(u16 *)(a1 + 0x44ea8u) = 209;
    *(u16 *)(a1 + v7 + 2) = 112;
    return target_0200ab0c(a1 + v8, 13);
  }
  return result;
}
