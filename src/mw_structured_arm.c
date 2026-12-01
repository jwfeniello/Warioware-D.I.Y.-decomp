/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

void main_0200138c_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bfcc8u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u8 *)(arg0 + 0xcu) = 0u;
    *(volatile u8 *)(arg0 + 0x14u) = 0u;
    *(volatile u8 *)(arg0 + 0x15u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
}

int * main_02001c0c_usa_body(int *result, int *a2)
{
  int v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

int  main_02001d04_usa_body(int a1)
{
  return (*(int ( **)(int))(*(u32 *)a1 + 8))(a1);
}

u32 main_02002700_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    return v0;
}

u32 main_02002718_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 1u;
    return v0;
}

int  main_02002b8c_usa_body(int result, u32 *a2)
{
  int v2;
  u32 *v3;

  if ( a2[2] != 0 )
  {
    v2 = *(u32 *)(result + 3072);
    *(u32 *)(result + 3072) = v2 + 1;
    v3 = (u32 *)(result + 16 * v2);
    *v3 = *a2;
    v3[1] = a2[1];
    v3[2] = a2[2];
    result = a2[3];
    v3[3] = result;
  }
  return result;
}

int  main_02005ca0_usa_body(int result)
{
  *(u32 *)(result + 4128) = (result + 31) & 0xFFFFFFE0;
  return result;
}

int  main_02006c98_usa_body(int result)
{
  *(u32 *)(result + 4300) = 0;
  *(u8 *)(result + 4304) = 0;
  *(u8 *)(result + 4305) = 0;
  return result;
}

void main_02007930_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffacu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
}

void main_02008c18_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffecu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xau) = 0u;
    *(volatile u16 *)(arg0 + 0xcu) = 0u;
    *(volatile u16 *)(arg0 + 0xeu) = 0u;
    *(volatile u8 *)(arg0 + 0x10u) = 0u;
}

int  main_020094d4_usa_body(int a1, int a2)
{
  int v2;
  int v3;
  int v4;

  v2 = *(unsigned short *)(a1 + 14);
  v3 = *(u32 *)(a1 + 4);
  if ( v2 == 1 )
    v4 = 1;
  else
    v4 = 2;
  return v3 + a2 * v4;
}

void main_0200d6f4_usa_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u16 *)arg1;
    *(volatile u16 *)arg0 = v0;
    u32 v2 = *(volatile s16 *)(arg1 + 2u);
    *(volatile u16 *)(arg0 + 2u) = v2;
    u32 v4 = *(volatile s16 *)(arg1 + 4u);
    *(volatile u16 *)(arg0 + 4u) = v4;
    u32 v6 = *(volatile s16 *)(arg1 + 6u);
    *(volatile u16 *)(arg0 + 6u) = v6;
    u32 v8 = *(volatile s16 *)(arg1 + 8u);
    *(volatile u16 *)(arg0 + 8u) = v8;
    u32 v10 = *(volatile u8 *)(arg1 + 0xau);
    *(volatile u8 *)(arg0 + 0xau) = v10;
    u32 v12 = *(volatile u8 *)(arg1 + 0xbu);
    *(volatile u8 *)(arg0 + 0xbu) = v12;
}

u32 main_0200eed4_usa_body(u32 arg0)
{
    u32 v0 = *(volatile s16 *)(arg0 + 0x14u);
    u32 v1 = *(volatile s16 *)(arg0 + 0x38u);
    return ((s32)((v0 + v1) << 16) >> 16);
}

u32 main_0200eeec_usa_body(u32 arg0)
{
    u32 v0 = *(volatile s16 *)(arg0 + 0x16u);
    u32 v1 = *(volatile s16 *)(arg0 + 0x3au);
    return ((s32)((v0 + v1) << 16) >> 16);
}

void main_02010ca0_usa_body(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = (v0 + ((0u - arg2) << 2));
}

int  main_0201683c_usa_body(int result)
{
  *(u32 *)result = 0;
  *(u32 *)(result + 4) = 20;
  *(u16 *)(result + 8) = 0;
  return result;
}

int  main_02016854_usa_body(int result, int a2, int a3, short a4)
{
  *(u32 *)result = a2;
  *(u32 *)(result + 4) = a3;
  *(u16 *)(result + 8) = a4;
  return result;
}

void main_02016fac_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 0x30u) = 0u;
    *(volatile u32 *)(arg0 + 0x34u) = 0u;
    *(volatile u32 *)(arg0 + 0x38u) = 1u;
    *(volatile u32 *)(arg0 + 0x3cu) = 1u;
    *(volatile u32 *)(arg0 + 0x40u) = 0u;
    *(volatile u32 *)(arg0 + 0x44u) = 0u;
    *(volatile u32 *)(arg0 + 0x48u) = 0u;
    *(volatile u32 *)(arg0 + 0x4cu) = 0u;
    *(volatile u8 *)(arg0 + 0x51u) = 0u;
    *(volatile u8 *)(arg0 + 0x50u) = 1u;
}

void main_020176e8_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0904u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 1u;
    u32 v4 = *(volatile u8 *)(arg0 + 0x2cu);
    *(volatile u8 *)(arg0 + 0x2cu) = (v4 & ~1u);
}

int  main_02017ef0_usa_body(int result, char a2)
{
  int v2;
  int v3;

  *(u8 *)(result + *(u32 *)(result + 36)) = a2;
  v2 = *(u32 *)(result + 36) + 1;
  *(u32 *)(result + 36) = v2;
  if ( v2 >= 32 )
    *(u32 *)(result + 36) = 0;
  v3 = *(u32 *)(result + 32);
  if ( v3 < 32 )
    *(u32 *)(result + 32) = v3 + 1;
  return result;
}

void main_020185d8_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0a28u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u8 *)(arg0 + 0x20u) = 0u;
    *(volatile u8 *)(arg0 + 0x21u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

int  main_02018a0c_usa_body(u32 *a1)
{
  return a1[5] + a1[7] * a1[6];
}

u32 main_02019234_usa_body(u32 arg0)
{
    return ((((((s32)arg0 >> 8) & 0xffu) | ((arg0 << 8) & 0xff00u)) << 16) >> 16);
}

int  main_0201a64c_usa_body(int a1, unsigned int a2)
{
  int v2;

  if ( a2 < 0x10 && *(u8 *)((v2 = a1 + 12 * a2) + 5408) != 0 )
    return *(unsigned short *)(v2 + 5410);
  else
    return 0;
}

int  main_0201aa14_usa_body(u32 *a1, unsigned int a2)
{
  int v2;

  v2 = a1[3];
  if ( v2 != 0 && a2 < a1[6] )
    return v2 + a1[7] * a2;
  else
    return 0;
}

int  main_0201b4fc_usa_body(int a1, int a2)
{
  if ( a2 == 13 )
    return a1 + 2292;
  if ( a2 == 14 )
    return a1 + 2372;
  return 0;
}

int  main_0201c338_usa_body(int a1, int *a2)
{
  int result;

  if ( *a2 == 255 )
    result = 1;
  else
    result = *a2 + 1;
  *a2 = result;
  return result;
}

int  main_0201d94c_usa_body(int result, int a2, int a3)
{
  *(u32 *)(result + 4) = a2;
  *(u32 *)(result + 8) = a3;
  return result;
}

int  main_0201dc54_usa_body(int a1)
{
  return *(unsigned char *)(a1 + 9151);
}

int  main_0201dc78_usa_body(int a1)
{
  return *(u32 *)(a1 + 9164);
}

int  main_0201de60_usa_body(int a1)
{
  int result;

  result = a1 + 4096;
  *(u8 *)(result + 2657) = 1;
  *(u8 *)(result + 2658) = 1;
  return result;
}

int  main_0201de74_usa_body(int a1)
{
  int result;

  result = a1 + 4096;
  *(u8 *)(result + 2657) = 0;
  *(u8 *)(result + 2658) = 1;
  return result;
}

u32 main_0201e9c0_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)((arg0 + 0x1000u) + 0xa5cu);
    *(volatile u32 *)v0 = 0u;
    *(volatile u16 *)(v0 + 4u) = 0u;
    *(volatile u32 *)(v0 + 8u) = 0u;
    *(volatile u16 *)(v0 + 0xcu) = 0u;
    *(volatile u16 *)(v0 + 0xeu) = 0u;
    *(volatile u16 *)(v0 + 0x10u) = 0u;
    *(volatile u16 *)(v0 + 0x12u) = 0u;
    *(volatile u16 *)(v0 + 0x14u) = 0u;
    *(volatile u16 *)(v0 + 0x18u) = 0u;
    *(volatile u16 *)(v0 + 0x32u) = 0u;
    *(volatile u16 *)(v0 + 0x34u) = 0u;
    *(volatile u16 *)(v0 + 0x36u) = 0u;
    u32 v13 = *(volatile u8 *)((arg0 + 0x1000u) + 0xa60u);
    *(volatile u8 *)((arg0 + 0x1000u) + 0xa61u) = v13;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xa62u) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb44u) = 1u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb45u) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb46u) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb47u) = 0u;
    *(volatile u16 *)((arg0 + 0x1b00u) + 0x48u) = 0u;
    *(volatile u16 *)((arg0 + 0x1b00u) + 0x4au) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb4cu) = 0u;
    return (arg0 + 0x1b00u);
}

u32 * main_020223ec_usa_body(int a1, int a2, int a3, int a4, int a5)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 1;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  return result;
}

u32 * main_02022410_usa_body(int a1, int a2, int a3, int a4, int a5)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 2;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  return result;
}

u32 * main_02022434_usa_body(int a1, int a2, int a3, int a4, int a5, int a6)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 5;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  result[101] = a6;
  return result;
}

u32 * main_02022460_usa_body(int a1, int a2, int a3, int a4, int a5)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 8;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  return result;
}

u32 * main_02022484_usa_body(int a1, int a2, int a3, int a4)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 10;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  return result;
}

u32 * main_020224a0_usa_body(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 11;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  result[101] = a6;
  result[102] = a7;
  result[103] = a8;
  return result;
}

u32 * main_020224dc_usa_body(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 12;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  result[101] = a6;
  result[102] = a7;
  return result;
}

int  main_02026428_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12792);
}

int  main_02026438_usa_body(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 504) = 0;
  return result;
}

int  main_0202644c_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12712);
}

int  main_0202645c_usa_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12708);
}

int  main_0202648c_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12713);
}

int  main_0202649c_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12714);
}

int  main_02026504_usa_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12720);
}

int  main_02026514_usa_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12724);
}

int  main_02026524_usa_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12732);
}

int  main_020266f4_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12772);
}

int  main_02026714_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12775);
}

int  main_02026724_usa_body(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 331) = 1;
  return result;
}

int  main_02026748_usa_body(int a1, int a2, int a3, int a4)
{
  int result;

  result = a1 + 12288;
  *(u8 *)(result + 333) = 1;
  *(u32 *)(result + 336) = a2;
  *(u32 *)(result + 340) = a3;
  *(u32 *)(result + 344) = a4;
  return result;
}

int  main_02026780_usa_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12776);
}

int  main_02026790_usa_body(u32 *a1, int a2, int a3, int a4)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 349) = 1;
  *(u32 *)(result + 352) = a2;
  *(u32 *)(result + 356) = a3;
  *(u32 *)(result + 360) = a4;
  return result;
}

int  main_020267b0_usa_body(u32 *a1, int a2, int a3, int a4)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 364) = 1;
  *(u32 *)(result + 368) = a2;
  *(u32 *)(result + 372) = a3;
  *(u32 *)(result + 376) = a4;
  return result;
}

int  main_020267f0_usa_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12791);
}

int  main_02026800_usa_body(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 382) = 1;
  return result;
}

int * main_02027398_usa_body(int *result, int *a2)
{
  int v2;

  v2 = *a2;
  *result = *a2;
  *(int *)((char *)result + *(u32 *)(v2 - 12)) = a2[1];
  result[1] = 0;
  result[2] = 0;
  result[3] = 0;
  return result;
}

int  main_02027d14_usa_body(int a1)
{
  return (*(int ( **)(int))(*(u32 *)a1 + 40))(a1);
}

int  main_020285b4_usa_body(int a1, int a2)
{
  switch ( a1 )
  {
    case 0:
      return (a2 << 16) + 1179648;
    case 1:
      return (a2 << 13) + 9568256;
    case 2:
      return 14336 * a2 + 10616832;
    default:
      return 0;
  }
}

short * ov019_021f0844_usa_body(short *result, short *a2)
{
  short v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

void main_02028b58_usa_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u16 *)arg0;
    u32 v1 = *(volatile u16 *)arg1;
    *(volatile u16 *)arg0 = v1;
    *(volatile u16 *)arg1 = v0;
}

int  main_02028c68_usa_body(int a1)
{
  int v1;
  int i;
  int v3;

  v1 = 0;
  for ( i = 0; i < 120; ++i )
  {
    v3 = *(unsigned char *)(a1 + i + 11313);
    if ( v3 != 0 )
      ++v1;
  }
  return v1;
}

int  main_0202a3dc_usa_body(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 4 * a2 + 2 * a3 + 1536;
  *(u16 *)(result + 212) = a4;
  return result;
}

int  main_0202a3f0_usa_body(int a1, int a2, int a3)
{
  return *(unsigned short *)(a1 + 4 * a2 + 2 * a3 + 1748);
}

int  main_0202a404_usa_body(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 182 * a2 + 2 * a3 + 1536;
  *(u16 *)(result + 224) = a4;
  return result;
}

int  main_0202a41c_usa_body(int a1, int a2, int a3)
{
  return *(unsigned short *)(a1 + 182 * a2 + 2 * a3 + 1760);
}

int  main_0202a448_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 2306);
}

int  main_0202a460_usa_body(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 6 * a2 + 2 * a3 + 2304;
  *(u16 *)(result + 62) = a4;
  return result;
}

int  main_0202a4c8_usa_body(int result, int a2, int a3, char a4)
{
  if ( a2 == 0 )
  {
    result += a3;
    *(u8 *)(result + 2669) = a4;
  }
  return result;
}

int  main_0202a4d8_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned char *)(a1 + a3 + 2669);
}

int  main_0202a4ec_usa_body(int result, int a2, int a3, char a4)
{
  if ( a2 == 0 )
  {
    result += a3;
    *(u8 *)(result + 2708) = a4;
  }
  return result;
}

int  main_0202a4fc_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned char *)(a1 + a3 + 2708);
}

int  main_0202a510_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3102);
}

int  main_0202a528_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3284);
}

int  main_0202a540_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3464);
}

int  main_0202a558_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3646);
}

int  main_0202a570_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3826);
}

int  main_0202a588_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 4008);
}

int  main_0202a5e0_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 8532);
}

int  main_0202a5f8_usa_body(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 8714);
}

int  main_0202a688_usa_body(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 180 * a2 + 2 * a3 + 10240;
  *(u16 *)(result + 102) = a4;
  return result;
}

int  main_0202d410_usa_body(int a1)
{
  switch ( a1 )
  {
    case 0:
      return 0x10000;
    case 1:
      return 0x2000;
    case 2:
      return 14336;
    default:
      return 0;
  }
}

unsigned int  main_0202dcec_usa_body(unsigned int result, unsigned int a2, unsigned int a3)
{
  if ( result < a2 )
    result = a2;
  if ( result > a3 )
    return a3;
  return result;
}

int  main_0202ec8c_usa_body(int a1, int a2)
{
  *(u8 *)(a1 + 276 * a2 + 47729) = 0;
  return 1;
}

int  main_020307c4_usa_body(int result)
{
  int i;
  int v2;

  for ( i = 0; i < 25; ++i )
  {
    v2 = result + i + 57344;
    *(u8 *)(v2 + 1501) = 0;
  }
  return result;
}

int  main_020307e8_usa_body(int a1, int a2)
{
  int result;

  result = a1 + a2 + 61440;
  *(u8 *)(result + 1664) = 1;
  return result;
}

int  main_02030fd8_usa_body(int a1, int a2, char a3)
{
  int result;

  result = a1 + 136 * a2 + 45056;
  *(u8 *)(result + 260) = a3;
  return result;
}

int  main_020314e8_usa_body(int a1, int a2)
{
  if ( a2 == -1 )
    return 0;
  else
    return a1 + 12548 + (a2 << 7);
}

int  main_02031560_usa_body(int a1, int a2)
{
  return *(unsigned char *)(a1 + a2 + 47713);
}

int  main_02031570_usa_body(int a1, int a2)
{
  return *(unsigned char *)(a1 + a2 + 47718);
}

int  main_02031580_usa_body(int a1, int a2)
{
  return *(unsigned char *)(a1 + a2 + 47723);
}

int  main_020315e4_usa_body(int a1)
{
  *(u8 *)(a1 + 58869) = 0;
  return a1 + 58845;
}

u32 main_02031868_usa_body(u32 arg0)
{
    return ((((arg0 + 1u) * (arg0 + 1u)) << 16) >> 16);
}

int  main_02031f8c_usa_body(int a1, int a2)
{
  *(u8 *)(a1 + 276 * a2 + 535) = 0;
  return 1;
}

int  main_02032274_usa_body(int a1, int a2)
{
  return a1 + 256 + 3072 * a2;
}

int  main_02033bc8_usa_body(int a1, int a2, char a3)
{
  int result;

  result = a1 + 280 * a2;
  *(u8 *)(result + 48) = a3;
  return result;
}

int  main_020346e8_usa_body(int result, int a2)
{
  int v2;

  v2 = 30720;
  *(u32 *)(result + 20) = 30720 * a2;
  *(u32 *)(result + 12) = a2 - 1;
  if ( *(u32 *)result != 0 )
  {
    if ( (*(u32 *)(result + 12) & 1) != 0 )
      v2 = 20480;
    else
      v2 = 40960;
  }
  *(u32 *)(result + 16) = v2;
  *(u8 *)(result + 24) = 0;
  return result;
}

u32 * main_02035e20_usa_body(u32 *result, int a2, int a3, int a4, int a5)
{
  result[6] = a2;
  result[7] = a3;
  result[8] = a4;
  result[9] = a5;
  return result;
}

u32 * main_0203734c_usa_body(u32 *result, int a2, int a3, int a4, int a5)
{
  *result = a2;
  result[1] = a3;
  result[2] = a4;
  result[3] = a5;
  return result;
}

int  main_02039d3c_usa_body(int a1)
{
  int result;

  result = a1 + 0x2000;
  *(u32 *)(result + 1216) = 600;
  return result;
}

u8 * main_0203b330_usa_body(u8 *result)
{
  result[32] &= ~0x80u;
  result[46628] = 0;
  result[46629] = 0;
  return result;
}

u8 * main_0203d480_usa_body(u8 *result, unsigned int a2, unsigned int a3)
{
  if ( (unsigned char)*result < a2 )
    *result = a2;
  if ( (unsigned char)*result > a3 )
    *result = a3;
  return result;
}

unsigned int * main_0203d49c_usa_body(unsigned int *result, unsigned int a2, unsigned int a3)
{
  if ( *result < a2 )
    *result = a2;
  if ( *result > a3 )
    *result = a3;
  return result;
}

int  main_020406a0_usa_body(int a1)
{
  int result;

  switch ( a1 )
  {
    case 2:
    case 4:
    case 5:
    case 7:
      result = 14;
      break;
    default:
      result = 1;
      break;
  }
  return result;
}

u32 * main_02042ad8_usa_body(u32 *result, int a2, int a3, int a4, int a5)
{
  result[109] = a2;
  result[110] = a3;
  result[111] = a4;
  result[112] = a5;
  return result;
}

u8 * main_02043a90_usa_body(u8 *result, unsigned int a2)
{
  if ( (unsigned char)*result > a2 )
    *result = a2;
  return result;
}

int  main_02043ad0_usa_body(int result, int a2)
{
  *(u32 *)(result + 188) = a2;
  *(u8 *)(result + 204) &= ~2u;
  return result;
}

u32 main_0204d160_usa_body(void)
{
    *(volatile u32 *)0x21cc9dcu = 0u;
    *(volatile u32 *)(0x21cc9dcu + 4u) = 0u;
    return 0u;
}

u32 * main_0204f4ac_usa_body(u32 *result, char a2, int a3, int a4, int a5)
{
  int v5;
  int v6;

  result[4] = a3;
  result[5] = a4;
  v5 = 0;
  result[6] = a5;
  do
  {
    v6 = result[v5++ + 4];
    if ( v6 != 0 )
      *(u8 *)(v6 + 188) = a2;
  }
  while ( v5 < 3 );
  return result;
}

u32 * main_020510c4_usa_body(u32 *result, int a2, int a3, int a4)
{
  *result = a2;
  result[1] = a3;
  result[2] = a4;
  return result;
}

int  main_02051d4c_usa_body(u32 *a1)
{
  while ( *a1 != 0 && a1[*a1] == 0 )
    --*a1;
  return 1;
}

char * main_020531cc_usa_body(char *result, char *a2)
{
  char v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

int  main_02054e28_usa_body(unsigned short *a1)
{
  unsigned short *v1;
  int v2;

  v1 = a1;
  do
    v2 = *v1++;
  while ( v2 != 0 );
  return v1 - a1 - 1;
}

int  main_02057304_usa_body(int result)
{
  *(u32 *)(result + 12) = 0;
  *(u32 *)(result + 16) = 0;
  if ( *(u32 *)(result + 32) == 0 )
  {
    result = *(u32 *)(result + 4);
    *(u8 *)result = 0;
  }
  return result;
}

int  main_02066c54_usa_body(u32 *a1, u32 *a2)
{
  return *a1 - *a2;
}

int  main_0206a7e0_usa_body(int a1)
{
  if ( a1 == 0 )
    return 0;
  if ( *(u32 *)(a1 + 4) == 2 )
    return *(u32 *)(a1 + 12);
  return a1 + 12;
}

int  main_0206b92c_usa_body(int *a1, char a2)
{
  int v2;
  int result;

  v2 = a1[2];
  a1[2] = v2 + 1;
  result = *a1;
  *(u8 *)(result + v2) = a2;
  return result;
}

int  main_0206c97c_usa_body(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 12);
  if ( v1 < 5 )
    return 0;
  if ( v1 == 5 )
    return 1;
  if ( v1 == 6 )
    return 2;
  return 3;
}

int  main_02071268_usa_body(int a1, int a2)
{
  int v2;

  v2 = *(u32 *)(a1 + 256);
  if ( v2 >= 254 )
    return 0;
  if ( a2 < 1 || a2 > 254 )
    return 0;
  *(u32 *)(a1 + 256) = v2 + 1;
  *(u8 *)(a1 + v2) = a2;
  return 1;
}

int  main_02071474_usa_body(unsigned int a1)
{
  if ( a1 < 0x1A )
    return (unsigned char)(a1 + 65);
  if ( a1 < 0x34 )
    return (unsigned char)(a1 + 71);
  if ( a1 < 0x3E )
    return (unsigned char)(a1 - 4);
  if ( a1 == 62 )
    return 43;
  if ( a1 == 63 )
    return 47;
  return 0;
}

void main_020716c4_usa_body(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u8 *)arg0 = arg1;
    u32 v1 = *(volatile u8 *)arg2;
    u32 v2 = *(volatile u8 *)(arg2 + 1u);
    *(volatile u8 *)(arg0 + 1u) = v1;
    *(volatile u8 *)(arg0 + 2u) = v2;
    u32 v5 = *(volatile u8 *)(arg2 + 2u);
    u32 v6 = *(volatile u8 *)(arg2 + 3u);
    *(volatile u8 *)(arg0 + 3u) = v5;
    *(volatile u8 *)(arg0 + 4u) = v6;
    *(volatile u32 *)(arg0 + 0x578u) = 5u;
}

u32 * main_02072ce4_usa_body(u32 *result, int a2)
{
  int v2;

  v2 = result[1];
  if ( v2 != 0 )
    *(u32 *)(v2 + 36) = a2;
  result[1] = a2;
  *(u32 *)(a2 + 36) = 0;
  if ( *result == 0 )
    *result = a2;
  ++result[2];
  return result;
}

int  main_02072d18_usa_body(int *a1)
{
  int v1;
  int v2;

  v1 = *a1;
  if ( *a1 != 0 )
  {
    v2 = *(u32 *)(v1 + 36);
    *a1 = v2;
    if ( v2 == 0 )
      a1[1] = 0;
    --a1[2];
  }
  return v1;
}

int  main_02073604_usa_body(int result, char a2)
{
  int v2;

  v2 = *(u32 *)(result + 64);
  if ( v2 < 20 )
  {
    *(u32 *)(result + 64) = v2 + 1;
    result += v2;
    *(u8 *)(result + 44) = a2;
  }
  return result;
}

u32 main_020738a8_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return ((((((s32)v0 >> 8) & 0xffu) | ((v0 << 8) & 0xff00u)) << 16) >> 16);
}

u32 main_020738f4_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 0xcu);
    return ((((((s32)v0 >> 8) & 0xffu) | ((v0 << 8) & 0xff00u)) << 16) >> 16);
}

int  main_020767d8_usa_body(int result)
{
  if ( result >= 7 )
    return 7;
  return result;
}

int  main_020773ac_usa_body(int a1)
{
  if ( **(u32 **)(a1 + 8) != 0 )
    return 0;
  else
    return 4;
}

int  main_020785b0_usa_body(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 100);
  if ( v1 == 0 )
    return *(u32 *)(a1 + 104);
  return v1;
}

int  main_0207b5f8_usa_body(unsigned short *a1, unsigned short *a2)
{
  int i;
  int v3;
  int v4;
  int v5;

  for ( i = 0; i < 3; ++i )
  {
    v4 = *a1++;
    v3 = v4;
    v5 = *a2++;
    if ( v3 != v5 )
      return 1;
  }
  return 0;
}

u32 main_02085a54_usa_body(void)
{
    u32 v0 = *(volatile u32 *)0x21cf50cu;
    *(volatile u32 *)((v0 + 0x2000u) + 0x264u) = 0xaaa082u;
    return (v0 + 0x2000u);
}

int  main_020874e8_usa_body(int a1, int a2)
{
  int i;

  for ( i = 0; i < 6; ++i )
  {
    if ( *(unsigned char *)(a1 + i) != *(unsigned char *)(a2 + i) )
      return 0;
  }
  return 1;
}

int  main_020876a8_usa_body(int result, int a2)
{
  u32 *v2;

  v2 = (u32 *)(a2 + *(unsigned short *)(result + 10));
  v2[1] = 0;
  *v2 = 0;
  *(u32 *)result = a2;
  *(u32 *)(result + 4) = a2;
  ++*(u16 *)(result + 8);
  return result;
}

int  main_020879b8_usa_body(u32 *a1, int a2)
{
  int v2;
  int v3;

  v2 = *(u32 *)(a2 + 8);
  v3 = *(u32 *)(a2 + 12);
  if ( v2 != 0 )
    *(u32 *)(v2 + 12) = v3;
  else
    *a1 = v3;
  if ( v3 != 0 )
    *(u32 *)(v3 + 8) = v2;
  else
    a1[1] = v2;
  return v2;
}

int  main_020879e0_usa_body(int *a1, int a2, int a3)
{
  int v3;

  *(u32 *)(a2 + 8) = a3;
  if ( a3 != 0 )
  {
    v3 = *(u32 *)(a3 + 12);
    *(u32 *)(a3 + 12) = a2;
  }
  else
  {
    v3 = *a1;
    *a1 = a2;
  }
  *(u32 *)(a2 + 12) = v3;
  if ( v3 != 0 )
    *(u32 *)(v3 + 8) = a2;
  else
    a1[1] = a2;
  return a2;
}

int  main_02087a10_usa_body(int *a1, short a2)
{
  int v2;

  v2 = *a1;
  *(u16 *)v2 = a2;
  *(u16 *)(v2 + 2) = 0;
  *(u32 *)(v2 + 4) = a1[1] - (v2 + 16);
  *(u32 *)(v2 + 8) = 0;
  *(u32 *)(v2 + 12) = 0;
  return v2;
}

u32 * main_02088058_usa_body(u32 *result)
{
  result[9] = result[6];
  result[11] = 0;
  return result;
}

u32 * main_0208806c_usa_body(u32 *result)
{
  int i;

  for ( i = result[11]; i != 0; i = *(u32 *)(i + 12) )
    *(u32 *)(i + 8) = result[7];
  result[10] = result[7];
  return result;
}

int  main_020883f8_usa_body(unsigned short *a1, unsigned int a2)
{
  unsigned short v3;
  int v4;

  if ( a2 >= *a1 )
    return 0;
  v3 = a1[1];
  v4 = *((u32 *)a1 + 1);
  if ( (v3 & 1) != 0 )
    return v4 + 16 * a2;
  else
    return v4 + 8 * a2;
}

unsigned int  main_02088938_usa_body(u32 *a1)
{
  return (unsigned int)((*a1 - *(u32 *)(a1[7] + 12)) << 13) >> 16;
}

int  main_020891a4_usa_body(int result)
{
  unsigned int v1;
  int v2;

  v1 = 0;
  *(u16 *)(result + 6) = 0;
  for ( *(u16 *)(result + 16) = 0; *(unsigned short *)(result + 12) > v1; *(u32 *)(*(u32 *)result + v2 + 20) = 0 )
  {
    v2 = 24 * v1;
    *(u16 *)(*(u32 *)result + v2) = 0;
    *(u32 *)(*(u32 *)result + 24 * v1 + 8) = 0;
    v1 = (unsigned short)(v1 + 1);
    *(u32 *)(*(u32 *)result + v2 + 12) = 0;
    *(u32 *)(*(u32 *)result + v2 + 16) = 0;
  }
  return result;
}

u32 * main_02089290_usa_body(u32 *result, u32 *a2)
{
  int v2;
  int v3;
  int v4;

  if ( *a2 != 0 )
    result[6] = *a2;
  v2 = a2[1];
  if ( v2 != 0 )
    result[7] = v2;
  v3 = a2[2];
  if ( v3 != 0 )
    result[8] = v3;
  v4 = a2[3];
  if ( v4 != 0 )
    result[9] = v4;
  return result;
}

int  main_02089708_usa_body(int result, int a2, int a3)
{
  *(u32 *)(result + 4 * a2) = a3;
  return result;
}

int  main_0208993c_usa_body(int result, short a2, short a3)
{
  if ( *(u32 *)result == 1 )
  {
    *(u16 *)(result + 18) |= 8u;
    *(u16 *)(result + 12) = a2;
    *(u16 *)(result + 14) = a3;
  }
  return result;
}

int  main_02089960_usa_body(int result, short a2)
{
  if ( *(u32 *)result == 1 )
  {
    *(u16 *)(result + 18) |= 4u;
    *(u16 *)(result + 16) = a2;
  }
  return result;
}

int  main_02089980_usa_body(int result, int a2, int a3)
{
  if ( *(u32 *)result == 1 )
  {
    *(u16 *)(result + 18) |= 2u;
    *(u32 *)(result + 4) = a2;
    *(u32 *)(result + 8) = a3;
  }
  return result;
}

int  main_0208bdbc_usa_body(u32 *a1)
{
  int v1;

  v1 = *(unsigned short *)*a1;
  *a1 += 2;
  return v1;
}

int  main_0208f59c_usa_body(int a1, int a2)
{
  int result;
  int v3;
  int v4;

  if ( a2 < 0 )
    return 0;
  if ( (unsigned int)a2 >= *(u32 *)(a1 + 28) )
    return 0;
  v3 = 12 * a2;
  v4 = *(u32 *)(a1 + 32 + 12 * a2);
  result = a1 + 32 + v3;
  if ( v4 == -1 )
    return 0;
  return result;
}

void main_0208f7c0_usa_body(u32 arg0, u32 arg1)
{
    *(volatile u16 *)0x4000280u = 1u;
    *(volatile u32 *)(0x4000280u + 0x10u) = 0u;
    *(volatile u32 *)(0x4000280u + 0x14u) = arg0;
    *(volatile u32 *)(0x4000280u + 0x18u) = arg1;
    *(volatile u32 *)(0x4000280u + 0x1cu) = 0u;
}

u32 main_0208fe30_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x4001000u;
    *(volatile u32 *)0x4001000u = ((v0 & ~7u) | arg0);
    return ((v0 & ~7u) | arg0);
}

u32 main_0208fe74_usa_body(void)
{
    *(volatile u16 *)0x21d45a0u = 0u;
    *(volatile u16 *)(0x21d45a0u + 2u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 4u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 6u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 8u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0xau) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0xcu) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0xeu) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x10u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x12u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x14u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x16u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x18u) = 0u;
    *(volatile u32 *)0x4000240u = 0u;
    *(volatile u8 *)(0x4000240u + 4u) = 0u;
    *(volatile u8 *)(0x4000240u + 5u) = 0u;
    *(volatile u8 *)(0x4000240u + 6u) = 0u;
    *(volatile u16 *)(0x4000240u + 8u) = 0u;
    return 0x21d45a0u;
}

u32 main_02090f70_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    return ((((s32)(v0 & 0x1f00u) >> 8) << 11) + 0x6200000u);
}

u32 main_02090fc4_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x400100au;
    return ((((s32)(v0 & 0x1f00u) >> 8) << 11) + 0x6200000u);
}

u32 main_02091208_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    return ((((s32)(v0 & 0x3cu) >> 2) << 14) + 0x6200000u);
}

u32 main_0209125c_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x400100au;
    return ((((s32)(v0 & 0x3cu) >> 2) << 14) + 0x6200000u);
}

int * main_020913d4_usa_body(int *result, int a2, int a3, int a4, int a5)
{
  *result = a2 | 0x40 | (a3 << 8) | ((a4 | (a5 << 8)) << 16);
  return result;
}

u32 main_020927f0_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 8u);
    *(volatile u32 *)(0x4000208u + 8u) = arg0;
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 main_0209281c_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 8u);
    *(volatile u32 *)(0x4000208u + 8u) = (v2 | arg0);
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 main_0209284c_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 8u);
    *(volatile u32 *)(0x4000208u + 8u) = (v2 & (~arg0));
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 main_0209287c_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 0xcu);
    *(volatile u32 *)(0x4000208u + 0xcu) = arg0;
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 main_02092b50_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 & ~0x80u);
    return (v0 & ~0x80u);
}

u32 main_02092b68_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 | 0x80u);
    return (v0 | 0x80u);
}

u32 main_02092bd4_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 & ~0x800u);
    return (v0 & ~0x800u);
}

u32 main_02092bec_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 | 0x800u);
    return (v0 | 0x800u);
}

int  main_02092dc0_usa_body(int *a1)
{
  int v1;
  int v2;

  v1 = *a1;
  if ( *a1 != 0 )
  {
    v2 = *(u32 *)(v1 + 128);
    *a1 = v2;
    if ( v2 != 0 )
    {
      *(u32 *)(v2 + 124) = 0;
    }
    else
    {
      a1[1] = 0;
      *(u32 *)(v1 + 120) = 0;
    }
  }
  return v1;
}

int  main_02092e48_usa_body(int *a1)
{
  int v1;
  int v2;

  v1 = *a1;
  if ( *a1 != 0 )
  {
    v2 = *(u32 *)(v1 + 16);
    *a1 = v2;
    if ( v2 != 0 )
      *(u32 *)(v2 + 20) = 0;
    else
      a1[1] = 0;
  }
  return v1;
}

u32 main_0209393c_usa_body(void)
{
    *(volatile u32 *)0x20c7cc0u = 0x82000001u;
    return 0x82000001u;
}

int  main_02094058_usa_body(int a1)
{
  return *(u32 *)(4 * a1 + 0x27FFDC4);
}

int  main_0209406c_usa_body(int a1)
{
  return *(u32 *)(4 * a1 + 0x27FFDA0);
}

u32 main_020946f4_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4000100u;
    return v0;
}

u32 * main_02098a98_usa_body(u32 *result)
{
  *result = 0;
  result[1] = 0;
  result[7] = 0;
  result[6] = 0;
  result[2] = 0;
  result[4] = 14;
  result[3] = 0;
  return result;
}

void main_0209986c_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x67452301u;
    *(volatile u32 *)(arg0 + 4u) = 0xefcdab89u;
    *(volatile u32 *)(arg0 + 8u) = 0x98badcfeu;
    *(volatile u32 *)(arg0 + 0xcu) = 0x10325476u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
}

void main_02099de0_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x67452301u;
    *(volatile u32 *)(arg0 + 4u) = 0xefcdab89u;
    *(volatile u32 *)(arg0 + 8u) = 0x98badcfeu;
    *(volatile u32 *)(arg0 + 0xcu) = 0x10325476u;
    *(volatile u32 *)(arg0 + 0x10u) = 0xc3d2e1f0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
}

int  main_0209ce04_usa_body(u32 *a1)
{
  return a1[2] + 60 * (a1[1] + 60 * *a1);
}

u32 main_020a5b00_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u32 *)arg0 = ((s32)(v0 & 0xcu) >> 2);
    u32 v2 = *(volatile u16 *)0x4000204u;
    *(volatile u32 *)(arg0 + 4u) = ((s32)(v2 & 0x10u) >> 4);
    u32 v4 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = ((v4 & ~0xcu) | 0xcu);
    u32 v6 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v6 & ~0x10u);
    return (v6 & ~0x10u);
}

u32 main_020a617c_usa_body(u32 arg0)
{
    return ((((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) + ((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) >> 8)) + (((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) + ((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) >> 8)) >> 16)) & 0xffu);
}

int  main_020a6200_usa_body(int result, char *a2, char *a3, unsigned int a4)
{
  char v4;
  unsigned int i;
  char v6;

  v4 = *a2;
  for ( i = 0; i < a4; v4 = *(u8 *)(result + (unsigned char)(v4 ^ v6)) )
  {
    v6 = *a3++;
    ++i;
  }
  *a2 = v4;
  return result;
}

int  main_020a62fc_usa_body(int result, unsigned int *a2, char *a3, unsigned int a4)
{
  unsigned int v4;
  unsigned int i;
  char v6;

  v4 = *a2;
  for ( i = 0; i < a4; v4 = *(u32 *)(result + 4 * (unsigned char)(v4 ^ v6)) ^ (v4 >> 8) )
  {
    v6 = *a3++;
    ++i;
  }
  *a2 = v4;
  return result;
}

int  main_020a6f78_usa_body(int result, char a2)
{
  if ( *(u32 *)result != 0 )
  {
    **(u8 **)(result + 4) = a2;
    --*(u32 *)result;
  }
  ++*(u32 *)(result + 4);
  return result;
}

int  main_020a7c48_usa_body(int result)
{
  if ( result < 0 )
    return -result;
  return result;
}

u32 * main_020a7c68_usa_body(u32 *result)
{
  int v1;

  result[9] = result[7];
  v1 = result[8];
  result[10] = v1;
  result[10] = v1 - (result[6] & result[11]);
  result[13] = result[6];
  return result;
}

int  main_020ad12c_usa_body(unsigned short *a1)
{
  int v1;
  int v2;

  v1 = -1;
  do
  {
    v2 = *a1++;
    ++v1;
  }
  while ( v2 != 0 );
  return v1;
}

u32 * itcm_01ff8178_usa_body(u32 *result, int a2, int a3)
{
  result[6] = a2;
  result[7] = a3;
  result[8] = 0;
  return result;
}

void itcm_01ff818c_usa_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffccu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

int  ov002_021dfe10_usa_body(int a1, char a2, int a3)
{
  int result;

  result = a1 + 0x2000;
  *(u32 *)(result + 2860) = *(u32 *)(result + 2860) & ~(1 << a2) | (a3 << a2);
  return result;
}

int  ov002_021ec6dc_usa_body(int a1, int a2)
{
  int result;

  result = a2 - 9;
  if ( a2 - 9 < 0 || result >= 5 )
    return -1;
  return result;
}

u32 ov002_021ed010_usa_body(u32 arg0)
{
    *(volatile u32 *)((arg0 + 0x22000u) + 0x154u) = 0x30u;
    u32 v1 = *(volatile u32 *)0x20bfc00u;
    u32 v2 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x22000u) + 0x140u) = v1;
    *(volatile u32 *)((arg0 + 0x22000u) + 0x144u) = v2;
    return (arg0 + 0x22000u);
}

u32 ov004_021ded94_usa_body(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 0x170u) = ((arg1 << 16) - arg1);
    *(volatile u32 *)(arg0 + 0x174u) = ((arg1 << 16) - arg1);
    *(volatile u16 *)((arg0 + 0x100u) + 0x78u) = ((arg2 << 8) - arg2);
    return (arg0 + 0x100u);
}

int  ov005_021de788_usa_body(int a1, int a2, int a3, int a4, int a5, int a6)
{
  if ( a1 == a4 )
  {
    if ( a2 == a5 )
    {
      if ( a3 == a6 )
        return 0;
      if ( a3 < a6 )
        return 1;
    }
    else if ( a2 < a5 )
    {
      return 1;
    }
  }
  else if ( a1 < a4 )
  {
    return 1;
  }
  return -1;
}

int  ov005_021e6ec4_usa_body(int a1)
{
  int result;

  result = a1 + 0x2000;
  *(u32 *)(result + 1560) = *(u32 *)(result + 1556);
  *(u8 *)(result + 1567) = 1;
  return result;
}

u32 ov005_021eb4d4_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x20bfc00u;
    u32 v1 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x2000u) + 0x588u) = v0;
    *(volatile u32 *)((arg0 + 0x2000u) + 0x58cu) = v1;
    return (arg0 + 0x2000u);
}

short * ov005_021fb690_usa_body(short *result, int a2, int a3)
{
  if ( *result < a2 )
    *result = a2;
  if ( *result > a3 )
    *result = a3;
  return result;
}

u32 ov005_021fcbcc_usa_body(u32 arg0, u32 arg1)
{
    *(volatile u16 *)(arg1 + 0x14u) = 0x80u;
    u32 v1 = *(volatile u16 *)((arg0 + 0x100u) + 0x36u);
    *(volatile u16 *)(arg1 + 0x16u) = (((s32)((v1 << 3) + ((v1 << 3) >> 31)) >> 1) + 0x4au);
    return (((s32)((v1 << 3) + ((v1 << 3) >> 31)) >> 1) + 0x4au);
}

int  ov005_021fce5c_usa_body(u32 *a1)
{
  u32 *v1;
  int result;

  v1 = a1 + 2048;
  a1[2420] = a1[2419];
  result = a1[35553];
  v1[373] = result;
  return result;
}

u32 ov005_021fff00_usa_body(u32 arg0)
{
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe81u) = 0u;
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe82u) = 0u;
    u32 v2 = *(volatile u32 *)0x20bfc00u;
    u32 v3 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x28000u) + 0xe84u) = v2;
    *(volatile u32 *)((arg0 + 0x28000u) + 0xe88u) = v3;
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe8cu) = 0u;
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe8du) = 0u;
    return (arg0 + 0x28000u);
}

int  ov011_021e1788_usa_body(int a1, int a2)
{
  if ( a2 == 5 )
    return 45;
  if ( a2 == 6 )
    return 46;
  return (short)(a2 + 40);
}

int  ov016_021e38b8_usa_body(int a1)
{
  int v1;
  int v2;
  int v3;
  int result;

  v1 = a1 + 49152;
  v2 = *(u32 *)(v1 + 1744);
  v3 = *(u32 *)(v1 + 1736);
  result = (unsigned short)v2;
  if ( v3 == v2 )
  {
    switch ( v3 )
    {
      case 0:
      case 1:
      case 3:
      case 6:
        result = 7;
        break;
      default:
        result = 6;
        break;
    }
  }
  return result;
}

int  ov017_021f1290_usa_body(int a1, int a2)
{
  return *(u32 *)(*(u32 *)a1 + 8) + 8 + a2 * *(unsigned short *)(*(u32 *)(*(u32 *)a1 + 8) + 2);
}

int  ov017_021f5e64_usa_body(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 122244);
  switch ( v1 )
  {
    case 2:
      return 1;
    case 4:
      return 2;
    case 8:
      return 3;
    case 16:
      return 4;
    default:
      return 0;
  }
}

int  ov017_021f5f54_usa_body(int a1, int a2)
{
  int v2;
  int v3;
  int v4;

  v2 = *(unsigned char *)(a1 + 118173);
  v3 = a1 + 0x2000;
  if ( v2 != 0 )
    v4 = *(u32 *)(v3 + 1312) + (a2 << 11);
  else
    v4 = *(u32 *)(v3 + 1308) + (a2 << 7);
  return v4 + 4;
}

u32 ov017_021fefa4_usa_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u8 *)((arg0 + 0x9000u) + 0x1c4u);
    *(volatile u8 *)((arg0 + 0x9000u) + 0x1c4u) = ((v0 & ~1u) | (arg1 & 1u));
    u32 v2 = *(volatile u8 *)((arg0 + 0x9000u) + 0x334u);
    *(volatile u8 *)((arg0 + 0x9000u) + 0x334u) = ((v2 & ~1u) | (arg1 & 1u));
    return (arg0 + 0x9000u);
}

int  ov018_021df454_usa_body(int a1)
{
  int result;

  *(u32 *)(a1 + 33400) = 0;
  *(u32 *)(a1 + 908) = 0;
  result = a1 + 12288;
  *(u32 *)(result + 3556) = 0;
  return result;
}

void ov018_021e81bc_usa_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile s8 *)arg0;
    u32 v1 = *(volatile s8 *)arg1;
    *(volatile u8 *)arg0 = v1;
    *(volatile u8 *)arg1 = v0;
}

int  ov018_021e8f1c_usa_body(int a1)
{
  int result;

  result = a1 + 176128;
  *(u32 *)(result + 1884) = -1;
  return result;
}

u32 ov018_021eaf00_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)((arg0 + 0x2b000u) + 0x74cu);
    *(volatile u16 *)((arg0 + 0xaa00u) + 8u) = ((v0 * 6u) + 0x50u);
    u32 v2 = *(volatile u32 *)0x21a2c48u;
    *(volatile u16 *)((arg0 + 0xaa00u) + 0xau) = ((v2 * 0x18u) + 0x3au);
    return ((v2 * 0x18u) + 0x3au);
}

int  ov018_021efbf0_usa_body(int a1)
{
  int result;

  result = a1 + 40960;
  *(u8 *)(result + 2132) &= ~0x80u;
  return result;
}

int  ov019_021e077c_usa_body(int a1)
{
  int result;

  result = a1 + 0x2000;
  *(u8 *)(result + 998) = 1;
  return result;
}

int  ov019_021f0d64_usa_body(u32 *a1)
{
  return a1[44568] - (a1[44569] + a1[44570]);
}

int  ov024_021ec6fc_usa_body(int a1)
{
  int result;

  result = a1 + 278528;
  *(u32 *)(result + 1888) = -1;
  *(u32 *)(result + 1892) = -1;
  return result;
}

void ov024_021ef748_usa_body(u32 arg0, u32 arg1)
{
    *(volatile u16 *)(arg0 + 0x4333cu) = 0x80u;
    *(volatile u16 *)(arg0 + (0x4333cu + 2u)) = arg1;
    *(volatile u16 *)(arg0 + (0x4333cu + 0x170u)) = 0x80u;
    *(volatile u16 *)(arg0 + 0x434aeu) = (arg1 - 0x100u);
}

u16 * ov029_021f27e4_usa_body(u16 *result, unsigned int a2, unsigned int a3)
{
  if ( (unsigned short)*result < a2 )
    *result = a2;
  if ( (unsigned short)*result > a3 )
    *result = a3;
  return result;
}

unsigned int  ov030_0220cb6c_usa_body(unsigned int result)
{
  if ( result > 2 )
    return (unsigned char)(result - 3);
  return result;
}

int  ov030_0220d68c_usa_body(int a1)
{
  if ( (unsigned int)(*(unsigned char *)(a1 + 3339) << 28) >> 30 == 1 )
    return 786432;
  else
    return 0x80000;
}

u32 ov030_0220f58c_usa_body(void)
{
    return 0x1da0u;
}

int  ov030_0220fcd0_usa_body(int a1)
{
  int i;
  unsigned int v2;

  for ( i = 0; i < 10; ++i )
  {
    v2 = *(unsigned char *)(a1 + i);
    if ( v2 < 0x20 || v2 > 0x7E )
      return 0;
  }
  return 1;
}

unsigned int  ov030_02211d58_usa_body(unsigned int result)
{
  if ( (result & 0x8000) != 0 )
    result &= ~0x8000u;
  return result;
}

u32 ov030_022127e0_usa_body(void)
{
    u32 v0 = *(volatile u32 *)0x2252768u;
    u32 v1 = *(volatile u32 *)((v0 + 0x1000u) + 4u);
    return v1;
}

int  ov030_02214744_usa_body(int a1)
{
  int i;

  for ( i = 0; i < 32; ++i )
  {
    if ( *(u8 *)(a1 + i) != 0 )
      return 1;
  }
  return 0;
}

int  ov030_02216f3c_usa_body(u16 *a1)
{
  int v1;

  v1 = 0;
  if ( *a1 != 0 )
  {
    do
      ++v1;
    while ( a1[v1] != 0 );
  }
  return v1;
}

void ov030_0222e1c4_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556f0u;
    *(volatile u32 *)((v0 + 0x1e000u) + 0x298u) = arg0;
}

u32 ov030_02230374_usa_body(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    *(volatile u16 *)0x4001008u = ((v0 & ~3u) | 3u);
    u32 v2 = *(volatile u16 *)(0x4001008u + 2u);
    *(volatile u16 *)(0x4001008u + 2u) = ((v2 & ~3u) | 3u);
    u32 v4 = *(volatile u16 *)(0x4001008u - 0x1000u);
    *(volatile u16 *)(0x4001008u - 0x1000u) = ((v4 & ~3u) | 3u);
    u32 v6 = *(volatile u16 *)0x400000au;
    *(volatile u16 *)0x400000au = ((v6 & ~3u) | 3u);
    u32 v8 = *(volatile u16 *)(0x400000au + 2u);
    *(volatile u16 *)(0x400000au + 2u) = ((v8 & ~3u) | 3u);
    return ((v8 & ~3u) | 3u);
}

void ov030_0223e04c_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557b8u;
    *(volatile u32 *)((v0 + 0x1000u) + 0x370u) = arg0;
}

u32 ov030_02241c74_usa_body(void)
{
    u32 v0 = *(volatile u32 *)0x22557ccu;
    u32 v1 = *(volatile u16 *)((v0 + 0x100u) + 0x44u);
    return v1;
}

short  ov030_02243484_usa_body(short result, short a2, short a3, short a4, u16 *a5)
{
  *a5 = result;
  a5[1] = a2;
  a5[2] = a3;
  a5[3] = a4;
  return result;
}

int  ov030_0224349c_usa_body(u16 *a1, u16 *a2, u16 *a3)
{
  int result;

  *a3 = *a1;
  a3[1] = a1[1];
  a3[2] = *a1 + *a2;
  result = (unsigned short)a1[1] + (unsigned short)a2[1];
  a3[3] = result;
  return result;
}

u32 ov030_0224440c_usa_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x225580cu;
    return ((v0 + (arg0 << 10)) + (arg1 << 3));
}

int  ov030_0224469c_usa_body(int a1, int a2)
{
  int i;

  for ( i = 0; i < a2; ++i )
  {
    if ( *(u8 *)(a1 + i) == 0 )
      break;
  }
  return i;
}

int  ov030_022446c8_usa_body(int a1, int a2, int a3)
{
  int v3;
  int i;
  short v5;
  int v6;

  v3 = a3 - 1;
  for ( i = 0; i < v3; *(u16 *)(a1 + v6) = v5 )
  {
    v5 = *(unsigned char *)(a2 + i);
    if ( *(u8 *)(a2 + i) == 0 )
      break;
    v6 = 2 * i++;
  }
  *(u16 *)(a1 + 2 * i) = 0;
  return i;
}

int  ov030_02244d3c_usa_body(int *a1, int a2, char a3, int a4)
{
  if ( (a2 & ~a4) != 0 )
    return 0;
  *a1 = *a1 & ~(a4 << a3) | (a2 << a3);
  return 1;
}

u32 ov030_02244dec_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return (0x1fffffu & (v0 >> 11));
}

int  ov030_02245d44_usa_body(u32 *a1, int a2, int a3)
{
  if ( *a1 != 0 )
    return 0;
  a1[7] = a2;
  a1[6] = a3;
  return 1;
}

int  ov030_02248f4c_usa_body(unsigned int a1)
{
  if ( a1 >= 0x41 && a1 <= 0x5A )
    return a1 - 65;
  if ( a1 >= 0x61 && a1 <= 0x7A )
    return a1 - 71;
  if ( a1 >= 0x30 && a1 <= 0x39 )
    return a1 + 4;
  if ( a1 == 46 )
    return 62;
  if ( a1 == 45 )
    return 63;
  return -1;
}

int  ov030_0224b778_usa_body(int a1, u32 *a2)
{
  int result;

  switch ( a1 )
  {
    case 0:
      *a2 = 0;
      result = 0;
      break;
    case 1:
      *a2 = 8;
      result = 2;
      break;
    case 2:
      *a2 = 8;
      result = 3;
      break;
    case 3:
      *a2 = 9;
      result = 1;
      break;
    default:
      result = 17;
      break;
  }
  return result;
}

int  ov030_0224b7d8_usa_body(int a1, u32 *a2)
{
  int result;

  *a2 = 20;
  switch ( a1 )
  {
    case 0:
      *a2 = 0;
      result = 0;
      break;
    case 1:
      result = 5;
      break;
    case 2:
      *a2 = 9;
      result = 1;
      break;
    case 3:
      result = 6;
      break;
    case 4:
      result = 7;
      break;
    case 5:
      result = 8;
      break;
    case 6:
      result = 9;
      break;
    case 7:
      result = 10;
      break;
    case 8:
      result = 11;
      break;
    case 9:
      result = 12;
      break;
    case 10:
      result = 13;
      break;
    case 11:
      result = 14;
      break;
    case 12:
      result = 15;
      break;
    case 13:
      result = 16;
      break;
    case 14:
      result = 17;
      break;
    default:
      result = 17;
      break;
  }
  return result;
}

int  ov030_0224bab4_usa_body(int a1, u32 *a2)
{
  int result;

  *a2 = 20;
  switch ( a1 )
  {
    case 0:
      *a2 = 0;
      result = 1;
      break;
    case 1:
      result = 23;
      break;
    case 2:
      result = 24;
      break;
    case 3:
      result = 25;
      break;
    case 4:
      result = 26;
      break;
    case 5:
      result = 27;
      break;
    case 6:
      result = 31;
      break;
    case 7:
      result = 28;
      break;
    default:
      result = 28;
      break;
  }
  return result;
}

void main_0200142c_eur_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c09d8u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u8 *)(arg0 + 0xcu) = 0u;
    *(volatile u8 *)(arg0 + 0x14u) = 0u;
    *(volatile u8 *)(arg0 + 0x15u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
}

void main_020079d0_eur_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0cbcu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
}

void main_02008cb8_eur_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0cfcu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xau) = 0u;
    *(volatile u16 *)(arg0 + 0xcu) = 0u;
    *(volatile u16 *)(arg0 + 0xeu) = 0u;
    *(volatile u8 *)(arg0 + 0x10u) = 0u;
}

void main_020177c4_eur_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c1614u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 1u;
    u32 v4 = *(volatile u8 *)(arg0 + 0x2cu);
    *(volatile u8 *)(arg0 + 0x2cu) = (v4 & ~1u);
}

void main_020186b4_eur_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c1738u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u8 *)(arg0 + 0x20u) = 0u;
    *(volatile u8 *)(arg0 + 0x21u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

int  main_020264f4_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12788);
}

int  main_02026504_eur_body(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 500) = 0;
  return result;
}

int  main_02026518_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12708);
}

int  main_02026528_eur_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12704);
}

int  main_02026558_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12709);
}

int  main_02026568_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12710);
}

int  main_020265d0_eur_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12716);
}

int  main_020265f0_eur_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12728);
}

int  main_020267c0_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12768);
}

int  main_020267e0_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12771);
}

int  main_0202684c_eur_body(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12772);
}

int  main_020268bc_eur_body(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12787);
}

u32 main_0204dd84_eur_body(void)
{
    *(volatile u32 *)0x21cd6dcu = 0u;
    *(volatile u32 *)(0x21cd6dcu + 4u) = 0u;
    return 0u;
}

u32 main_02086678_eur_body(void)
{
    u32 v0 = *(volatile u32 *)0x21d020cu;
    *(volatile u32 *)((v0 + 0x2000u) + 0x264u) = 0xaaa082u;
    return (v0 + 0x2000u);
}

u32 main_02090a98_eur_body(void)
{
    *(volatile u16 *)0x21d52a0u = 0u;
    *(volatile u16 *)(0x21d52a0u + 2u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 4u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 6u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 8u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0xau) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0xcu) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0xeu) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0x10u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0x12u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0x14u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0x16u) = 0u;
    *(volatile u16 *)(0x21d52a0u + 0x18u) = 0u;
    *(volatile u32 *)0x4000240u = 0u;
    *(volatile u8 *)(0x4000240u + 4u) = 0u;
    *(volatile u8 *)(0x4000240u + 5u) = 0u;
    *(volatile u8 *)(0x4000240u + 6u) = 0u;
    *(volatile u16 *)(0x4000240u + 8u) = 0u;
    return 0x21d52a0u;
}

u32 main_02094560_eur_body(void)
{
    *(volatile u32 *)0x20c89d0u = 0x82000001u;
    return 0x82000001u;
}

void itcm_01ff818c_eur_body(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0cdcu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0x14u) = 0u;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

u32 ov002_021edcf8_eur_body(u32 arg0)
{
    *(volatile u32 *)((arg0 + 0x22000u) + 0x154u) = 0x30u;
    u32 v1 = *(volatile u32 *)0x20c08ecu;
    u32 v2 = *(volatile u32 *)(0x20c08ecu + 4u);
    *(volatile u32 *)((arg0 + 0x22000u) + 0x140u) = v1;
    *(volatile u32 *)((arg0 + 0x22000u) + 0x144u) = v2;
    return (arg0 + 0x22000u);
}

u32 ov005_021ec358_eur_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x20c08ecu;
    u32 v1 = *(volatile u32 *)(0x20c08ecu + 4u);
    *(volatile u32 *)((arg0 + 0x2000u) + 0x588u) = v0;
    *(volatile u32 *)((arg0 + 0x2000u) + 0x58cu) = v1;
    return (arg0 + 0x2000u);
}

int  ov005_021fe138_eur_body(u32 *a1)
{
  u32 *v1;
  int result;

  v1 = a1 + 2048;
  a1[2420] = a1[2419];
  result = a1[36289];
  v1[373] = result;
  return result;
}

u32 ov005_022011e4_eur_body(u32 arg0)
{
    *(volatile u8 *)((arg0 + 0x29000u) + 0xa01u) = 0u;
    *(volatile u8 *)((arg0 + 0x29000u) + 0xa02u) = 0u;
    u32 v2 = *(volatile u32 *)0x20c08ecu;
    u32 v3 = *(volatile u32 *)(0x20c08ecu + 4u);
    *(volatile u32 *)((arg0 + 0x29000u) + 0xa04u) = v2;
    *(volatile u32 *)((arg0 + 0x29000u) + 0xa08u) = v3;
    *(volatile u8 *)((arg0 + 0x29000u) + 0xa0cu) = 0u;
    *(volatile u8 *)((arg0 + 0x29000u) + 0xa0du) = 0u;
    return (arg0 + 0x29000u);
}

u32 ov018_021ebc00_eur_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)((arg0 + 0x2b000u) + 0x74cu);
    *(volatile u16 *)((arg0 + 0xaa00u) + 8u) = ((v0 * 6u) + 0x50u);
    u32 v2 = *(volatile u32 *)0x21a3948u;
    *(volatile u16 *)((arg0 + 0xaa00u) + 0xau) = ((v2 * 0x18u) + 0x3au);
    return ((v2 * 0x18u) + 0x3au);
}

u32 ov054_022134e0_eur_body(void)
{
    u32 v0 = *(volatile u32 *)0x2253468u;
    u32 v1 = *(volatile u32 *)((v0 + 0x1000u) + 4u);
    return v1;
}

void ov054_0222eec4_eur_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22563f0u;
    *(volatile u32 *)((v0 + 0x1e000u) + 0x298u) = arg0;
}

void ov054_0223ed4c_eur_body(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22564b8u;
    *(volatile u32 *)((v0 + 0x1000u) + 0x370u) = arg0;
}

u32 ov054_02242974_eur_body(void)
{
    u32 v0 = *(volatile u32 *)0x22564ccu;
    u32 v1 = *(volatile u16 *)((v0 + 0x100u) + 0x44u);
    return v1;
}

u32 ov054_0224510c_eur_body(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x225650cu;
    return ((v0 + (arg0 << 10)) + (arg1 << 3));
}
