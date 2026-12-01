/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_01ff8364();
extern int target_0200136c();
extern int target_02001c50();
extern int target_02001cf0();
extern int target_0200274c();
extern int target_020027ec();
extern int target_02005b84();
extern int target_02005ba4();
extern int target_02005c24();
extern int target_02005c44();
extern int target_02005e68();
extern int target_02005f08();
extern int target_0200604c();
extern int target_020060ec();
extern int target_020061c8();
extern int target_02006268();
extern int target_020074dc();
extern int target_0200757c();
extern int target_0200772c();
extern int target_020077cc();
extern int target_02007994();
extern int target_020079c0();
extern int target_020079ec();
extern int target_02007a34();
extern int target_02007a60();
extern int target_02007a8c();
extern int target_02008d08();
extern int target_02008da8();
extern int target_02008dec();
extern int target_02008e8c();
extern int target_02009380();
extern int target_02009420();
extern int target_02009770();
extern int target_02009810();
extern int target_02009b20();
extern int target_02009bc0();
extern int target_0200aa6c();
extern int target_0200ab0c();
extern int target_0200bea0();
extern int target_0200bf04();
extern int target_0200bf40();
extern int target_0200bfa4();
extern int target_0200c3cc();
extern int target_0200c46c();
extern int target_0200c4b8();
extern int target_0200c594();
extern int target_0200d75c();
extern int target_0200d814();
extern int target_0200d838();
extern int target_0200d8f0();
extern int target_0200e4a4();
extern int target_0200e580();
extern int target_0200ea20();
extern int target_0200eafc();
extern int target_0200ee2c();
extern int target_0200ef08();
extern int target_0200f084();
extern int target_0200f160();
extern int target_02011910();
extern int target_020119ec();
extern int target_0202a4fc();
extern int target_0202af70();
extern int target_0202d3e8();
extern int target_0202d690();
extern int target_0202dcec();
extern int target_0202df08();
extern int target_0202e1b0();
extern int target_0202e3b4();
extern int target_0202e80c();
extern int target_0202eed4();
extern int target_02030964();
extern int target_02030b08();
extern int target_02031458();
extern int target_02031484();
extern int target_02031628();
extern int target_02031f78();
extern int target_020388fc();
extern int target_02038ca0();
extern int target_02039428();
extern int target_020397cc();
extern int target_02039dbc();
extern int target_0203a8e0();
extern int target_0204645c();
extern int target_0204674c();
extern int target_02047080();
extern int target_02047370();
extern int target_0208bf78();
extern int target_0208cb9c();
extern int target_0208dba4();
extern int target_0208dbbc();
extern int target_0208e7c8();
extern int target_0208e7e0();
extern int target_0208f04c();
extern int target_0208f6f8();
extern int target_0208fc70();
extern int target_0209031c();
extern int target_02093140();
extern int target_020934dc();
extern int target_02093d64();
extern int target_02093e28();
extern int target_02094100();
extern int target_02094a4c();
extern int target_02094c8c();
extern int target_020958b0();
extern int target_021ed69c();
extern int target_021ed7c4();
extern int target_021ee39c();
extern int target_021ee4c4();
extern int target_021fcbcc();
extern int target_021fdea8();
extern int target_022063dc();
extern int target_022075c4();

u32 * main_02001c50_usa_call(u32 *result, int a2)
{
  int v2;
  int v3;

  v2 = result[1];
  if ( v2 == -1 )
  {
    ++result[2];
    result[4] = result[3];
    v3 = result[3] + a2;
  }
  else
  {
    *result = v2;
    result[1] = -1;
    v3 = 0;
    result[2] = 0;
  }
  result[3] = v3;
  return result;
}

int  main_02005000_usa_call(int result)
{
  while ( result > 255 )
    result -= 256;
  while ( result < 0 )
    result += 256;
  return result;
}

int  main_02005d5c_usa_call(int a1)
{
  int v2;
  int i;
  int v4;
  int result;
  u32 *v6;

  target_0208bf78();
  v2 = target_020061c8(a1);
  target_0208f04c(v2);
  target_02005e68(a1);
  for ( i = 0; i < 3; ++i )
  {
    v4 = a1 + 4 * i;
    result = *(u32 *)(v4 + 872496);
    v6 = (u32 *)(v4 + 872496);
    if ( result != 0 )
    {
      target_0208dbbc();
      result = target_0208dba4(*v6);
      *v6 = 0;
    }
  }
  return result;
}

int  main_02006ec8_usa_call(int result, int a2, int a3, int a4)
{
  u32 *v4;

  v4 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    target_0200772c();
    *v4 = a3;
    v4[1] = a2;
    v4[2] = a4;
    target_02093140(v4 + 3, 0x2006c44u, v4, v4 + 1075, 4096, 19);
    return target_020934dc(v4 + 3);
  }
  return result;
}

int  main_02007188_usa_call(int result, int a2, int a3)
{
  u32 *v3;

  v3 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    target_0200772c();
    *v3 = 0;
    v3[1] = a2;
    v3[2] = a3;
    target_02093140(v3 + 3, 0x2006c70u, v3, v3 + 1075, 4096, 19);
    return target_020934dc(v3 + 3);
  }
  return result;
}

int  main_020074dc_usa_call(int result, int a2, int a3, int a4)
{
  u32 *v4;

  v4 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    target_0200772c();
    *v4 = a3;
    v4[1] = a2;
    v4[2] = a4;
    target_02093140(v4 + 3, 0x2006c18u, v4, v4 + 1075, 4096, 19);
    return target_020934dc(v4 + 3);
  }
  return result;
}

int  main_02007de0_usa_call(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 7; ++i )
  {
    target_02007994(a1 + 12 * i, 256);
    result = target_020079ec(a1 + 12 * i, 0);
  }
  return result;
}

int  main_02007e24_usa_call(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 7; ++i )
    result = target_020079c0(a1 + 12 * i);
  return result;
}

int  main_02009b20_usa_call(int a1)
{
  int i;
  int v3;
  int result;

  for ( i = 0; i < 8; ++i )
  {
    v3 = a1 + 20 * i;
    *(u16 *)(v3 + 14) = 0;
    result = target_02008d08(v3, 1);
    *(u8 *)(v3 + 16) = 0;
  }
  return result;
}

int  main_02009b64_usa_call(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 8; ++i )
    result = target_02008dec(a1 + 20 * i);
  return result;
}

int  main_0200ba60_usa_call(int result, int a2)
{
  if ( result == 26 )
  {
    result = *(u32 *)(a2 + 16) + **(unsigned char **)(a2 + 16) - 1;
    *(u32 *)(a2 + 16) = result;
  }
  return result;
}

int  main_0200bfd4_usa_call(int a1, int a2, int a3, int a4, int a5, int a6, int a7, char a8)
{
  if ( a8 != 0 )
    return target_0200bea0(a1, a2, a3, a4, a5, a6, a7);
  target_0200bf04(a1, a2, a3, a4, a5, a6, a7);
  return a2;
}

int  main_02018080_usa_call(int a1, int a2)
{
  int i;

  for ( i = *(u32 *)(a1 + 36) - 1 - a2; i < 0; i += 32 )
    ;
  return a1 + i;
}

int  main_0201abac_usa_call(int result)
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

int  main_0201cfc8_usa_call(int result, int a2)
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

int  main_0201ea50_usa_call(int result)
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

int  main_0201ea74_usa_call(int a1)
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

int  main_02025d84_usa_call(int a1, int a2)
{
  if ( a2 == 0 )
    return 1;
  *(u32 *)(a1 + 4080) = 0;
  *(u8 *)(a1 + 4084) = 1;
  return 0;
}

int  main_02028870_usa_call(int a1)
{
  int i;
  u8 v4[8];

  target_02094c8c(v4);
  for ( i = 0; i < 6; ++i )
  {
    if ( v4[i] != *(u8 *)(a1 + i + 11640) )
      return 0;
  }
  return 1;
}

int  main_0202966c_usa_call(int a1, int a2)
{
  int v2;
  int i;

  v2 = a1 + 182 * a2;
  for ( i = 0; i < 90; ++i )
  {
    if ( *(u16 *)(v2 + 2 * i + 1760) == 0 )
      return 0;
  }
  return 1;
}

int  main_0202a5a0_usa_call(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 24 * a3 + 2 * a4 + 4188);
}

int  main_0202a5c0_usa_call(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 24 * a3 + 2 * a4 + 6372);
}

int  main_0202a610_usa_call(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 6 * a3 + 2 * a4 + 9256);
}

int  main_0202a630_usa_call(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return a1 + 9256 + 6 * a3;
}

int  main_0202a64c_usa_call(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 6 * a3 + 2 * a4 + 9802);
}

int  main_0202a66c_usa_call(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return a1 + 9802 + 6 * a3;
}

int  main_0202a788_usa_call(int result)
{
  int v1;
  u32 *v2;

  v1 = 0;
  *(u32 *)(result + 166660) = 0;
  *(u8 *)(result + 166664) = 0;
  *(u32 *)(result + 166668) = 0;
  *(u32 *)(result + 166672) = 0;
  *(u32 *)(result + 166676) = 0;
  *(u32 *)(result + 166680) = 0;
  *(u32 *)(result + 166684) = 0;
  *(u32 *)(result + 166688) = 0;
  *(u32 *)(result + 166692) = 0;
  *(u8 *)(result + 166696) = 0;
  *(u8 *)(result + 166697) = 0;
  *(u32 *)(result + 143360) = 0;
  *(u32 *)(result + 166700) = 0;
  do
  {
    v2 = (u32 *)(result + 4 * v1 + 163840);
    v2[716] = 0;
    v2[719] = 0;
    ++v1;
    v2[722] = 0;
  }
  while ( v1 < 3 );
  *(u32 *)(result + 166740) = 0;
  return result;
}

int  main_0202c364_usa_call(int a1)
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
  target_02094c8c(a1 + 11640);
  *(u32 *)(a1 + 16) = 0;
  *(u32 *)(a1 + 16) = target_0202d3e8(a1, 12288);
  target_02093e28(a1, 12288);
  target_020074dc((int)0x219f920u, 12288 * *(u32 *)(a1 + 166660), a1, 12288);
  *(u8 *)(a1 + 166664) = 0;
  return a1 + 163840;
}

int  main_0202d3e8_usa_call(int a1, unsigned int a2)
{
  int v2;
  unsigned int i;
  int v4;

  v2 = 0;
  for ( i = 0; i < a2; ++i )
  {
    v4 = *(unsigned char *)(a1 + i);
    v2 += v4;
  }
  return v2;
}

int  main_0202daa4_usa_call(int a1, int a2)
{
  int i;
  int j;
  int k;

  if ( *(unsigned char *)(a1 + 165) != *(unsigned char *)(a2 + 165) )
    return 0;
  if ( *(unsigned short *)(a1 + 224) != *(unsigned short *)(a2 + 224) )
    return 0;
  if ( *(u32 *)(a1 + 228) != *(u32 *)(a2 + 228) )
    return 0;
  if ( *(u32 *)(a1 + 212) != *(u32 *)(a2 + 212) )
    return 0;
  if ( *(u32 *)(a1 + 24) != *(u32 *)(a2 + 24) )
    return 0;
  for ( i = 0; i < 4; ++i )
  {
    if ( *(u32 *)(a1 + 4 * i + 240) != *(u32 *)(a2 + 4 * i + 240) )
      return 0;
  }
  for ( j = 0; j < 19; ++j )
  {
    if ( *(unsigned char *)(a1 + j + 72) != *(unsigned char *)(a2 + j + 72) )
      return 0;
  }
  for ( k = 0; k < 6; ++k )
  {
    if ( *(unsigned char *)(a1 + k + 218) != *(unsigned char *)(a2 + k + 218) )
      return 0;
  }
  return 1;
}

int  main_0202dde8_usa_call(int a1)
{
  int i;
  unsigned int v3;

  for ( i = 0; i < 6; ++i )
  {
    v3 = target_0202d690(a1 + 8 * i, 0, 4);
    if ( target_0202dcec(v3, 0, 6u) == 0 )
      break;
  }
  return i;
}

int  main_0202e370_usa_call(int a1, int a2)
{
  int i;

  for ( i = 0; i < 6; ++i )
  {
    if ( target_0202e3b4(a1, a2, i) != 0 )
      return 1;
  }
  return 0;
}

int  main_0202ed64_usa_call(int a1, int a2)
{
  if ( target_02030b08() != 0 )
    return 0;
  *(u8 *)(a1 + a2 + 63104) = 0;
  return 1;
}

int  main_02030f50_usa_call(int a1, int a2)
{
  int i;

  for ( i = 0; i < 4; ++i )
  {
    if ( target_02031458(a1, a2, i) != 0 )
      return i;
  }
  return -1;
}

int  main_02030fec_usa_call(int a1, unsigned int a2)
{
  if ( target_02030964(a1, a2) )
    return *(unsigned char *)(a1 + 136 * a2 + 45316);
  else
    return 0;
}

int  main_020425c4_usa_call(int a1, int a2, int a3, int a4)
{
  int result;

  if ( a2 != 0 )
  {
    *(u16 *)(a2 + 20) = 128;
    result = 84;
    *(u16 *)(a2 + 22) = 84;
  }
  if ( a3 != 0 )
  {
    *(u16 *)(a3 + 20) = 144;
    result = 84;
    *(u16 *)(a3 + 22) = 84;
  }
  if ( a4 != 0 )
  {
    *(u16 *)(a4 + 20) = 153;
    *(u16 *)(a4 + 22) = 84;
    return 84;
  }
  return result;
}

int  main_02044cb0_usa_call(int a1, short a2, short a3)
{
  int i;
  int result;

  *(u16 *)(a1 + 3668) = a2;
  *(u16 *)(a1 + 3670) = a3;
  target_0200ea20(a1 + 3648, 1);
  for ( i = 0; i < 3; ++i )
    result = target_02011910(a1 + 3864 + 368 * i);
  return result;
}

short * main_02044d8c_usa_call(int a1)
{
  short *result;
  int v2;

  result = (short *)(a1 + 4864);
  v2 = result[125];
  if ( result[126] > v2 )
  {
    result[126] = v2;
    result[127] += 13;
  }
  return result;
}

int  main_02046620_usa_call(int a1, int a2, int a3, int a4)
{
  int result;
  int i;
  int v10;

  result = target_0204645c(a1);
  for ( i = 0; i < a4; ++i )
  {
    v10 = target_0208f6f8((a4 * a4 - i * i) << 12);
    result = target_0204674c(a1, i, a2, a3, (16 * (v10 + ((unsigned int)(v10 >> 11) >> 20))) >> 16);
  }
  return result;
}

int  main_0204668c_usa_call(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;
  int i;
  unsigned short v11;

  result = target_0204645c(a1);
  for ( i = 0; i < a5; ++i )
  {
    v11 = target_0200c4b8(i, 0, a5, a4, 1);
    result = target_0204674c(a1, i, a2, a3, v11);
  }
  return result;
}

int  main_02046700_usa_call(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;
  int i;

  result = target_0204645c(a1);
  for ( i = 0; i < a5; ++i )
    result = target_0204674c(a1, i, a2, a3, a4);
  return result;
}

int  main_02083ca4_usa_call(int a1, int a2)
{
  while ( a2 != 0 && *(u16 *)(a1 + 2 * a2 - 2) == 0 )
    --a2;
  return a2;
}

int  main_020896ec_usa_call(int result)
{
  int i;

  for ( i = 0; i < 3; ++i )
    *(u32 *)(result + 4 * i) = -1;
  return result;
}

int  ov002_021e65f4_usa_call(int a1, int a2, int a3)
{
  target_0200d814(a2 + 36);
  if ( a3 != 0 )
  {
    target_0200d75c(a2 + 36, 0, -1, -64, 0, 4);
    return target_0200d75c(a2 + 36, 8, -1, 0, 0, 0);
  }
  else
  {
    target_0200d75c(a2 + 36, 0, -1, *(short *)(a2 + 56), 0, 2);
    return target_0200d75c(a2 + 36, 8, -1, -64, 0, 0);
  }
}

int  ov002_021e97a4_usa_call(int a1, int a2)
{
  int v2;
  int i;

  v2 = 0x21a2d24u + 6 * a2;
  for ( i = 0; i < 3; ++i )
  {
    if ( *(u16 *)(v2 + 2 * i + 10904) != 0 )
      return 1;
  }
  return 0;
}

int  ov004_021de6b0_usa_call(int a1)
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
    target_0200274c();
    *(u32 *)(a1 + 2244) = 0;
    return 0;
  }
  return result;
}

int  ov004_021e37e4_usa_call(int a1)
{
  int v1;
  int v2;
  int result;

  v1 = 0;
  v2 = 0x21a2d24u;
  do
  {
    result = target_0202a4fc(v2, 0, v1);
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

int ov005_021deb3c_usa_call()
{
  int v0;
  int i;

  v0 = 0x21a0ad0u;
  for ( i = 0; i < 8; ++i )
    target_02008dec(v0 + 20 * i);
  return target_02009b20(0x21a0ad0u);
}

int  ov005_021f46a4_usa_call(int a1)
{
  int i;
  int result;

  target_0200ea20(a1 + 72436, 0);
  target_0200ea20(a1 + 81484, 0);
  target_0200ea20(a1 + 98572, 0);
  target_0200ea20(a1 + 83172, 0);
  target_0200ea20(a1 + 95412, 0);
  target_0200ea20(a1 + 98940, 0);
  for ( i = 0; i < 24; ++i )
    result = target_0200ea20(a1 + 72652 + 368 * i, 0);
  return result;
}

int  ov005_021fcb2c_usa_call(int a1, int a2, int a3, int a4)
{
  int result;

  if ( a3 != 0 )
    target_020388fc(a1, a4, a2, 256, 1, 11, 12, 20);
  else
    target_020388fc(a1, a4, a2, 256, 1, 11, 12, 0);
  *(u8 *)(a1 + 167212) = 0;
  result = target_0200ea20(a1 + 165192, 1);
  if ( a3 != 0 )
    return target_021fcbcc(a1, a3);
  return result;
}

int  ov018_021f29fc_usa_call(int a1, int a2)
{
  int result;
  int v4;

  result = a1 + 0x20000;
  v4 = *(unsigned char *)(a2 + 188) - 6;
  if ( *(u32 *)(result + 2544) != v4 )
  {
    *(u32 *)(result + 2544) = v4;
    target_0200f084(a1 + 107108, *(short *)(a2 + 20), *(short *)(a2 + 22), 8, 4);
    return target_02005ba4(a1 + 9632, 14);
  }
  return result;
}

int  ov019_021efcd8_usa_call(int a1)
{
  int v2;
  int v3;
  int v4;
  int result;

  *(u32 *)(a1 + 177972) = 2;
  target_02001c50(a1 + 177968, 0);
  *(u8 *)(a1 + 88) &= ~0x80u;
  target_0200ea20(a1 + 136824, 1);
  v2 = target_022063dc(a1);
  v3 = target_0200c3cc(0x21a2760u, v2 + 1310858);
  target_02038ca0(a1, a1 + 9512, v3);
  target_0200ee2c(a1 + 12056, 1);
  target_0200e4a4(a1 + 12792);
  target_0200ee2c(a1 + 21256, 1);
  target_0200ee2c(a1 + 21624, 1);
  target_0200136c(0x220f170u);
  target_02009380(0x21a0ad0u, 0x220f334u, 0, 0);
  target_02009770(0x21a0b0cu, 3, 4, 481, 32, 5);
  v4 = target_0200604c(0x20ca010u, 32);
  result = target_02039dbc(v4);
  if ( result != 0 )
    return target_02005b84(a1 + 10728, 0x16eu);
  return result;
}

int  ov023_021eb4c0_usa_call(int a1, int a2)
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
  target_021ed7c4(a1, i, (int *)0x21ee1d4u, 6);
  for ( j = v2; j > 64; j -= 60 )
    ;
  result = target_021ed69c(a1, j, (int *)0x21ee708u, 13);
  if ( v2 > 18 )
  {
    v7 = 0x44ea8u;
    v8 = 0x44ea8u + 180;
    *(u16 *)(a1 + 0x44ea8u) = 209;
    *(u16 *)(a1 + v7 + 2) = 112;
    return target_0200aa6c(a1 + v8, 13);
  }
  return result;
}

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
