/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkGamePatternUsed main_0202ec8c_usa_body
#define CopyGameBackground main_0202efe4_usa_call
#define ClearGameB main_0203029c_usa_call
#define ClearGameBackground main_020302c0_usa_call
#define ClearAllGameObjects main_020302ec_usa_call
#define ClearObjectAnimationEntry main_0203039c_usa_call
#define ResetAllMicrogameObjects main_02030688_usa_call
#define ClearAllWinConditions main_0203075c_usa_call
#define ClearGameCommand main_020307c4_usa_body
#define MarkGamePartUnpainted main_020307e8_usa_body
#define GetObjectName main_02030f94_usa_call
#define SetObjectSize main_02030fd8_usa_body
#define CountUsedObjectSlots main_0203137c_usa_call
#define CountActiveMicrogameObjects main_020313b4_usa_call
#define CountObjectAnimations main_02031408_usa_call
#define GetGameBackground main_02031490_usa
#define GetObjectFrameTiles_02031498 main_02031498_usa_call
#define GetObjectFrameTiles_020314c0 main_020314c0_usa_call
#define GetArtBlockPixels main_020314e8_usa_body
#define GetFirstObjectFrameTiles main_02031504_usa_call
#define GetGamePreview main_0203152c_usa
#define GetGameSongVolume main_02031560_usa_body
#define GetGameSongPan main_02031570_usa_body
#define GetGameSongInstrument main_02031580_usa_body
#define IsObjectSlotUsed target_02030964
#define MemFill32 target_02095568
#define GetObjectFrameTile target_020310dc
#define GetObjectArtFrameCount target_02031458
#define DeleteObjectArt target_02030328
#define InitGameSongPatterns target_020304f0
#define ClearAllObjectRules target_0203064c
#define ClearWinConditionGroup target_02030708
#define IsObjectRuleSlotUsed target_02030a34
#define FirstObjectFrameTile target_02031118
#define CompactObjectArtBlocks target_02031728
#define MemCopy32 target_020955c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DeleteObjectArt();
extern int InitGameSongPatterns();
extern int ClearAllObjectRules();
extern int ClearWinConditionGroup();
extern int IsObjectSlotUsed();
extern int IsObjectRuleSlotUsed();
extern int GetObjectFrameTile();
extern int FirstObjectFrameTile();
extern int GetObjectArtFrameCount();
extern int CompactObjectArtBlocks();
extern int MemFill32();
extern int MemCopy32();

int  MarkGamePatternUsed(int a1, int a2)
{
  *(u8 *)(a1 + 276 * a2 + 47729) = 0;
  return 1;
}

int  CopyGameBackground(int a1, int a2)
{
  MemCopy32(a2 + 256, a1 + 256, 12288);
  *(u8 *)(a1 + 12545) = 0;
  return a1 + 12288;
}

int  ClearGameB(int a1)
{
  MemFill32(0, a1, 0x10000);
  return InitGameSongPatterns(a1);
}

int  ClearGameBackground(int a1)
{
  MemFill32(0xeeeeeeeeu, a1 + 256, 12288);
  *(u8 *)(a1 + 12545) = 1;
  return a1 + 12288;
}

int  ClearAllGameObjects(int a1)
{
  int i;
  int result;

  MemFill32(0, a1 + 12548, 0x8000);
  for ( i = 0; i < 15; ++i )
    result = DeleteObjectArt(a1, i);
  return result;
}

int  ClearObjectAnimationEntry(int a1, int a2, int a3)
{
  if ( IsObjectSlotUsed(a1) == 0 )
    return 0;
  if ( GetObjectArtFrameCount(a1, a2, a3) == 0 )
    return 0;
  *(u8 *)(a1 + 136 * a2 + 28 * a3 + 45338) = 0;
  CompactObjectArtBlocks(a1);
  return 1;
}

int  ResetAllMicrogameObjects(int a1)
{
  signed int i;
  int result;

  for ( i = 0; i < 15; ++i )
    result = ClearAllObjectRules(a1, i);
  return result;
}

int  ClearAllWinConditions(int a1)
{
  signed int i;
  int result;

  for ( i = 0; i < 6; ++i )
    result = ClearWinConditionGroup(a1, i);
  return result;
}

int  ClearGameCommand(int result)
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

int  MarkGamePartUnpainted(int a1, int a2)
{
  int result;

  result = a1 + a2 + 61440;
  *(u8 *)(result + 1664) = 1;
  return result;
}

int  GetObjectName(int a1, unsigned int a2)
{
  if ( !IsObjectSlotUsed(a1, a2) )
    return 0;
  *(u8 *)(a1 + 136 * a2 + 45336) = 0;
  return a1 + 45318 + 136 * a2;
}

int  SetObjectSize(int a1, int a2, char a3)
{
  int result;

  result = a1 + 136 * a2 + 45056;
  *(u8 *)(result + 260) = a3;
  return result;
}

int  CountUsedObjectSlots(int a1)
{
  int v1;
  signed int i;

  v1 = 0;
  for ( i = 0; i < 15; ++i )
  {
    if ( IsObjectSlotUsed(a1, i) )
      ++v1;
  }
  return v1;
}

int  CountActiveMicrogameObjects(int a1)
{
  int v1;
  signed int i;

  v1 = 0;
  for ( i = 0; i < 15; ++i )
  {
    if ( IsObjectSlotUsed(a1, i) && IsObjectRuleSlotUsed(a1, i, 0) )
      ++v1;
  }
  return v1;
}

int  CountObjectAnimations(int a1, unsigned int a2)
{
  int v5;
  int i;
  int v7;

  if ( !IsObjectSlotUsed(a1, a2) )
    return 0;
  v5 = 0;
  for ( i = 0; i < 4; ++i )
  {
    v7 = GetObjectArtFrameCount(a1, a2, i);
    if ( v7 >= 1 )
      ++v5;
  }
  return v5;
}

u32 GetGameBackground(u32 arg0)
{
    return (arg0 + 0x100u);
}

int  GetObjectFrameTiles_02031498(int a1, unsigned int a2, unsigned int a3, int a4)
{
  int v5;

  v5 = GetObjectFrameTile(a1, a2, a3, a4);
  if ( v5 == -1 )
    return 0;
  else
    return a1 + 12548 + (v5 << 7);
}

int  GetObjectFrameTiles_020314c0(int a1, unsigned int a2, unsigned int a3, int a4)
{
  int v5;

  v5 = GetObjectFrameTile(a1, a2, a3, a4);
  if ( v5 == -1 )
    return 0;
  else
    return a1 + 12548 + (v5 << 7);
}

int  GetArtBlockPixels(int a1, int a2)
{
  if ( a2 == -1 )
    return 0;
  else
    return a1 + 12548 + (a2 << 7);
}

int  GetFirstObjectFrameTiles(int a1, unsigned int a2)
{
  int v3;

  v3 = FirstObjectFrameTile(a1, a2);
  if ( v3 == -1 )
    return 0;
  else
    return a1 + 12548 + (v3 << 7);
}

u32 GetGamePreview(u32 arg0)
{
    return ((arg0 + 0x2a80u) + 0xc000u);
}

int  GetGameSongVolume(int a1, int a2)
{
  return *(unsigned char *)(a1 + a2 + 47713);
}

int  GetGameSongPan(int a1, int a2)
{
  return *(unsigned char *)(a1 + a2 + 47718);
}

int  GetGameSongInstrument(int a1, int a2)
{
  return *(unsigned char *)(a1 + a2 + 47723);
}
