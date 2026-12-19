/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveMatchesMacAddress main_02028870_usa_call
#define IsStorageCategoryFull main_0202966c_usa_call
#define GetSlotWeeklySales main_0202a5a0_usa_call
#define GetBuiltinWeeklySales main_0202a5c0_usa_call
#define GetSlotBestScore main_0202a610_usa_call
#define GetSlotBestScores main_0202a630_usa_call
#define GetBuiltinBestScore main_0202a64c_usa_call
#define GetBuiltinBestScores main_0202a66c_usa_call
#define InitSaveManagerState main_0202a788_usa_call
#define FlushAndWriteSaveChecksum main_0202c364_usa_call
#define ByteChecksum main_0202d3e8_usa_call
#define IsSameCreation main_0202daa4_usa_call
#define CountRuleConditions main_0202dde8_usa_call
#define HasAnyRuleSet main_0202e370_usa_call
#define MarkGamePartPainted main_0202ed64_usa_call
#define OS_GetMacAddress target_02094c8c
#define StartBackupWrite target_020074dc
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define RuleHasLessonEntries target_0202e3b4
#define IsGamePartPainted target_02030b08
#define DC_FlushRange target_02093e28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int StartBackupWrite();
extern int target_0202d3e8();
extern int ReadRuleBits();
extern int ClampUnsigned_0202dcec();
extern int RuleHasLessonEntries();
extern int IsGamePartPainted();
extern int DC_FlushRange();
extern int OS_GetMacAddress();

int  SaveMatchesMacAddress(int a1)
{
  int i;
  u8 v4[8];

  OS_GetMacAddress(v4);
  for ( i = 0; i < 6; ++i )
  {
    if ( v4[i] != *(u8 *)(a1 + i + 11640) )
      return 0;
  }
  return 1;
}

int  IsStorageCategoryFull(int a1, int a2)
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

int  GetSlotWeeklySales(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 24 * a3 + 2 * a4 + 4188);
}

int  GetBuiltinWeeklySales(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 24 * a3 + 2 * a4 + 6372);
}

int  GetSlotBestScore(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 6 * a3 + 2 * a4 + 9256);
}

int  GetSlotBestScores(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return a1 + 9256 + 6 * a3;
}

int  GetBuiltinBestScore(int a1, int a2, int a3, int a4)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 6 * a3 + 2 * a4 + 9802);
}

int  GetBuiltinBestScores(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return a1 + 9802 + 6 * a3;
}

int  InitSaveManagerState(int result)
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

int  FlushAndWriteSaveChecksum(int a1)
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
  OS_GetMacAddress(a1 + 11640);
  *(u32 *)(a1 + 16) = 0;
  *(u32 *)(a1 + 16) = target_0202d3e8(a1, 12288);
  DC_FlushRange(a1, 12288);
  StartBackupWrite((int)0x219f920u, 12288 * *(u32 *)(a1 + 166660), a1, 12288);
  *(u8 *)(a1 + 166664) = 0;
  return a1 + 163840;
}

int  ByteChecksum(int a1, unsigned int a2)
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

int  IsSameCreation(int a1, int a2)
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

int  CountRuleConditions(int a1)
{
  int i;
  unsigned int v3;

  for ( i = 0; i < 6; ++i )
  {
    v3 = ReadRuleBits(a1 + 8 * i, 0, 4);
    if ( ClampUnsigned_0202dcec(v3, 0, 6u) == 0 )
      break;
  }
  return i;
}

int  HasAnyRuleSet(int a1, int a2)
{
  int i;

  for ( i = 0; i < 6; ++i )
  {
    if ( RuleHasLessonEntries(a1, a2, i) != 0 )
      return 1;
  }
  return 0;
}

int  MarkGamePartPainted(int a1, int a2)
{
  if ( IsGamePartPainted() != 0 )
    return 0;
  *(u8 *)(a1 + a2 + 63104) = 0;
  return 1;
}
