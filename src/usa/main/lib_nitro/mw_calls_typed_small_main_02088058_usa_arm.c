/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetStreamPosition_02088058 main_02088058_usa_body
#define PropagateFieldToList main_0208806c_usa_body
#define FindBlockABNKAndInit main_020881dc_usa_call
#define NNS_G2dGetUnpackedCellBank main_020883bc_usa_call
#define NNS_G2dGetCellDataByIdx main_020883f8_usa_body
#define FindBlockCHARAndInit main_020884bc_usa_call
#define AddSelfToField14_020884f8 main_020884f8_usa
#define FindBlockCHARAndInitAlt main_02088508_usa_call
#define AddSelfToField14_02088544 main_02088544_usa_call
#define FindBlockPLTTAndInit main_02088554_usa_call
#define AddSelfToField0C main_02088590_usa
#define GetNscrScreenData main_020885a0_usa_call
#define GetIndirectField4 main_02088778_usa
#define GetAnimationFrameIndex main_02088938_usa_body
#define InitAnimationState main_02088954_usa_call
#define ClearList main_02088994_usa
#define FillBuffer16Wrapper main_02088a40_usa_call
#define ResetRecordPairTable main_020891a4_usa_body
#define InitBufferPool main_02089220_usa_call
#define SetNonNullCallbacks main_02089290_usa_body
#define StoreArrayWord main_02089708_usa_body
#define SetNodeScale main_0208993c_usa_body
#define SetNodeRotation main_02089960_usa_body
#define SetNodeTranslation main_02089980_usa_body
#define Fill16 target_020954c8
#define NNS_G2dFindBinaryBlock target_020885d4
#define NNS_G2dUnpackNAN target_02088224
#define NNS_G2dUnpackNCE target_02088420
#define FillWords_02095524 target_02095524
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int NNS_G2dUnpackNAN();
extern int NNS_G2dUnpackNCE();
extern int target_020884f8();
extern int target_02088544();
extern int target_02088590();
extern int NNS_G2dFindBinaryBlock();
extern int target_02088994();
extern int target_020891a4();
extern int Fill16();
extern int FillWords_02095524();

u32 * ResetStreamPosition_02088058(u32 *result)
{
  result[9] = result[6];
  result[11] = 0;
  return result;
}

u32 * PropagateFieldToList(u32 *result)
{
  int i;

  for ( i = result[11]; i != 0; i = *(u32 *)(i + 12) )
    *(u32 *)(i + 8) = result[7];
  result[10] = result[7];
  return result;
}

int  FindBlockABNKAndInit(int a1, u32 *a2)
{
  int v3;
  int v4;

  v3 = NNS_G2dFindBinaryBlock(a1, 0x41424e4bu);
  v4 = v3;
  if ( v3 != 0 )
  {
    NNS_G2dUnpackNAN(v3 + 8);
    *a2 = v4 + 8;
    return 1;
  }
  else
  {
    *a2 = 0;
    return 0;
  }
}

int  NNS_G2dGetUnpackedCellBank(int a1, u32 *a2)
{
  int v3;
  int v4;

  v3 = NNS_G2dFindBinaryBlock(a1, 0x4345424bu);
  v4 = v3;
  if ( v3 != 0 )
  {
    NNS_G2dUnpackNCE(v3 + 8);
    *a2 = v4 + 8;
    return 1;
  }
  else
  {
    *a2 = 0;
    return 0;
  }
}

int  NNS_G2dGetCellDataByIdx(unsigned short *a1, unsigned int a2)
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

int  FindBlockCHARAndInit(int a1, u32 *a2)
{
  int v3;
  int v4;

  v3 = NNS_G2dFindBinaryBlock(a1, 0x43484152u);
  v4 = v3;
  if ( v3 != 0 )
  {
    target_020884f8(v3 + 8);
    *a2 = v4 + 8;
    return 1;
  }
  else
  {
    *a2 = 0;
    return 0;
  }
}

void AddSelfToField14_020884f8(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x14u);
    *(volatile u32 *)(arg0 + 0x14u) = (v0 + arg0);
}

int  FindBlockCHARAndInitAlt(int a1, u32 *a2)
{
  int v3;
  int v4;

  v3 = NNS_G2dFindBinaryBlock(a1, 0x43484152u);
  v4 = v3;
  if ( v3 != 0 )
  {
    target_02088544(v3 + 8);
    *a2 = v4 + 8;
    return 1;
  }
  else
  {
    *a2 = 0;
    return 0;
  }
}

void AddSelfToField14_02088544(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x14u);
    *(volatile u32 *)(arg0 + 0x14u) = (v0 + arg0);
}

int  FindBlockPLTTAndInit(int a1, u32 *a2)
{
  int v3;
  int v4;

  v3 = NNS_G2dFindBinaryBlock(a1, 0x504c5454u);
  v4 = v3;
  if ( v3 != 0 )
  {
    target_02088590(v3 + 8);
    *a2 = v4 + 8;
    return 1;
  }
  else
  {
    *a2 = 0;
    return 0;
  }
}

void AddSelfToField0C(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0xcu);
    *(volatile u32 *)(arg0 + 0xcu) = (v0 + arg0);
}

int  GetNscrScreenData(int a1, u32 *a2)
{
  int v3;

  v3 = NNS_G2dFindBinaryBlock(a1, 0x5343524eu);
  if ( v3 != 0 )
  {
    *a2 = v3 + 8;
    return 1;
  }
  else
  {
    *a2 = 0;
    return 0;
  }
}

u32 GetIndirectField4(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    u32 v1 = *(volatile u32 *)v0;
    return v1;
}

unsigned int  GetAnimationFrameIndex(u32 *a1)
{
  return (unsigned int)((*a1 - *(u32 *)(a1[7] + 12)) << 13) >> 16;
}

int  InitAnimationState(u32 *a1)
{
  target_02088994(a1 + 8);
  *a1 = 0;
  a1[1] = 0;
  a1[2] = 0;
  a1[3] = 1;
  a1[4] = 0;
  a1[5] = 4096;
  a1[6] = 0;
  a1[7] = 0;
  return 4096;
}

void ClearList(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xcu) = 0u;
}

int FillBuffer16Wrapper()
{
  Fill16(192, 0x21cf664u, 1024);
  Fill16(192, 0x21cfba4u, 1024);
  Fill16(192, 0x21d00e4u, 1024);
  Fill16(0xffffu, 0x21cf564u, 256);
  Fill16(0xffffu, 0x21cfaa4u, 256);
  Fill16(0xffffu, 0x21cffe4u, 256);
  Fill16(0xffffu, 0x21cfa64u, 64);
  Fill16(0xffffu, 0x21cffa4u, 64);
  return Fill16(0xffffu, 0x21d04e4u, 64);
}

int  ResetRecordPairTable(int result)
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

int  InitBufferPool(int a1, int a2, int a3, short a4, int a5, short a6, int a7)
{
  short v7;

  v7 = a3;
  *(u32 *)(a1 + 44) = 0;
  FillWords_02095524(0, a2, 24 * a3);
  *(u32 *)a1 = a2;
  *(u16 *)(a1 + 12) = v7;
  *(u16 *)(a1 + 4) = a4;
  *(u32 *)(a1 + 8) = a5;
  *(u16 *)(a1 + 14) = a6;
  *(u32 *)(a1 + 20) = a7;
  *(u32 *)(a1 + 24) = 0;
  *(u32 *)(a1 + 28) = 0;
  *(u32 *)(a1 + 32) = 0;
  *(u32 *)(a1 + 36) = 0;
  target_020891a4(a1);
  return 1;
}

u32 * SetNonNullCallbacks(u32 *result, u32 *a2)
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

int  StoreArrayWord(int result, int a2, int a3)
{
  *(u32 *)(result + 4 * a2) = a3;
  return result;
}

int  SetNodeScale(int result, short a2, short a3)
{
  if ( *(u32 *)result == 1 )
  {
    *(u16 *)(result + 18) |= 8u;
    *(u16 *)(result + 12) = a2;
    *(u16 *)(result + 14) = a3;
  }
  return result;
}

int  SetNodeRotation(int result, short a2)
{
  if ( *(u32 *)result == 1 )
  {
    *(u16 *)(result + 18) |= 4u;
    *(u16 *)(result + 16) = a2;
  }
  return result;
}

int  SetNodeTranslation(int result, int a2, int a3)
{
  if ( *(u32 *)result == 1 )
  {
    *(u16 *)(result + 18) |= 2u;
    *(u32 *)(result + 4) = a2;
    *(u32 *)(result + 8) = a3;
  }
  return result;
}
