/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_020283ac main_020283ac_usa_call
#define DoNothing_020283b0 main_020283b0_usa_call
#define DeleteGameApp main_020283b4_usa_call
#define DestructGameApp main_020283d8_usa_call
#define DestructBootScene main_02028500_usa_call
#define DeleteBootScene main_0202851c_usa_call
#define DoNothing_02028560 main_02028560_usa_call
#define GetSaveBlockOffset main_020285b4_usa_body
#define InitSaveDataAndClear main_0202874c_usa_call
#define SwapHalfwords_02028b58 main_02028b58_usa_body
#define CountUsedRecordSlots main_02028c68_usa_body
#define SetPairSlotEntry main_0202a3dc_usa_body
#define GetPairSlotEntry main_0202a3f0_usa_body
#define SetShelfSlotEntry main_0202a404_usa_body
#define GetShelfSlotEntry main_0202a41c_usa_body
#define GetJobSlotEntry main_0202a448_usa_body
#define SetSmallSlotEntry main_0202a460_usa_body
#define SetJobStatus main_0202a4c8_usa_body
#define GetJobStatus main_0202a4d8_usa_body
#define SetTechniqueStatus main_0202a4ec_usa_body
#define GetTechniqueStatus main_0202a4fc_usa_body
#define GetSlotTotalSales main_0202a510_usa_body
#define GetBuiltinTotalSales main_0202a528_usa_body
#define GetSlotSalesToday main_0202a540_usa_body
#define DestructCompositeBase target_02002090
#define OperatorDelete_02002878 target_02002878
#define InitializeSaveData target_0202862c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructCompositeBase();
extern int OperatorDelete_02002878();
extern int InitializeSaveData();

void DoNothing_020283ac(void)
{
}

void DoNothing_020283b0(void)
{
}

int * DeleteGameApp(int *a1)
{
  DestructCompositeBase(a1, (int *)0x20c0b80u);
  OperatorDelete_02002878((int)a1);
  return a1;
}

int * DestructGameApp(int *a1)
{
  DestructCompositeBase(a1, (int *)0x20c0b80u);
  return a1;
}

int * DestructBootScene(int *a1)
{
  DestructCompositeBase(a1, (int *)0x20c0d58u);
  return a1;
}

int * DeleteBootScene(int *a1)
{
  DestructCompositeBase(a1, (int *)0x20c0d58u);
  OperatorDelete_02002878((int)a1);
  return a1;
}

void DoNothing_02028560(void)
{
}

int  GetSaveBlockOffset(int a1, int a2)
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

int  InitSaveDataAndClear(u32 *a1)
{
  InitializeSaveData((int)a1);
  a1[431] = 0;
  a1[432] = 0;
  a1[433] = 0;
  return 0;
}

void SwapHalfwords_02028b58(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u16 *)arg0;
    u32 v1 = *(volatile u16 *)arg1;
    *(volatile u16 *)arg0 = v1;
    *(volatile u16 *)arg1 = v0;
}

int  CountUsedRecordSlots(int a1)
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

int  SetPairSlotEntry(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 4 * a2 + 2 * a3 + 1536;
  *(u16 *)(result + 212) = a4;
  return result;
}

int  GetPairSlotEntry(int a1, int a2, int a3)
{
  return *(unsigned short *)(a1 + 4 * a2 + 2 * a3 + 1748);
}

int  SetShelfSlotEntry(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 182 * a2 + 2 * a3 + 1536;
  *(u16 *)(result + 224) = a4;
  return result;
}

int  GetShelfSlotEntry(int a1, int a2, int a3)
{
  return *(unsigned short *)(a1 + 182 * a2 + 2 * a3 + 1760);
}

int  GetJobSlotEntry(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 2306);
}

int  SetSmallSlotEntry(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 6 * a2 + 2 * a3 + 2304;
  *(u16 *)(result + 62) = a4;
  return result;
}

int  SetJobStatus(int result, int a2, int a3, char a4)
{
  if ( a2 == 0 )
  {
    result += a3;
    *(u8 *)(result + 2669) = a4;
  }
  return result;
}

int  GetJobStatus(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned char *)(a1 + a3 + 2669);
}

int  SetTechniqueStatus(int result, int a2, int a3, char a4)
{
  if ( a2 == 0 )
  {
    result += a3;
    *(u8 *)(result + 2708) = a4;
  }
  return result;
}

int  GetTechniqueStatus(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned char *)(a1 + a3 + 2708);
}

int  GetSlotTotalSales(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3102);
}

int  GetBuiltinTotalSales(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3284);
}

int  GetSlotSalesToday(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3464);
}
