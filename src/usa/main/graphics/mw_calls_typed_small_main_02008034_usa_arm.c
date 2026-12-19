/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructArray7 main_02008034_usa_call
#define DeleteResourceHolder_02008058 main_02008058_usa_call
#define DestructImageBufferB main_02008094_usa_call
#define DoNothing_0200814c main_0200814c_usa_call
#define DoNothing_02008150 main_02008150_usa_call
#define LoadSceneBackgroundCharData main_02008a28_usa_call
#define ConstructTilemap main_02008c18_usa_body
#define DestructTilemap main_02008c44_usa_call
#define DeleteResourceHolder_02008c78 main_02008c78_usa_call
#define ReleaseTileBuffer main_02008dec_usa_call
#define LoadTileResourceAt main_02008fac_usa_call
#define SetupBgWithResource main_02008fc8_usa_call
#define GetTilemapCellAddressByIndex main_020094d4_usa_body
#define UploadBgLayers main_02009c10_usa_call
#define ConstructArray8 main_02009e10_usa_call
#define DestructSpriteImage main_02009ec8_usa_call
#define GetSpriteImageCell main_02009ee8_usa_call
#define ComputeSpriteAffinePosition main_02009f0c_usa_call
#define ApplyIndexedResourceFrame main_0200a9fc_usa_call
#define SetAnimationIfChanged main_0200aa6c_usa_call
#define DoNothing_0200ac5c main_0200ac5c_usa_call
#define CopyWordQuad main_0200b19c_usa
#define LoadCellBankFile main_0200b288_usa_call
#define LoadCellBankFromMemory main_0200b2f4_usa_call
#define UploadTilemapCells target_02009498
#define FreeHeapLocked target_0200274c
#define DrawSpriteImageOnScreen target_02009fbc
#define AllocWithFlags target_02002730
#define MI_UncompressLZ8 target_02095860
#define OperatorDelete_02002878 target_02002878
#define CopyTilemapCells target_02008f1c
#define FindBlockCEBKAndInit target_020883bc
#define MemCopy32 target_020955c4
#define DestroyArray target_020b6020
#define LoadFile target_02001304
#define UploadSpriteTilesToVram target_020087c8
#define SetSpriteAnimationIndex target_0200aa2c
#define GetArrayElement16 target_02088374
#define GetSpriteFrameEntry target_020883f8
#define FindBlockCHARAndInit target_020884bc
#define SetAnimationWithSequence target_02089ac8
#define G2_GetBG0ScrPtr target_02090f3c
#define GetSubBg0ScreenBase target_02090f70
#define G2_GetBG1ScrPtr target_02090f90
#define GetSubBg1ScreenBase target_02090fc4
#define G2_GetBG2ScrPtr target_02090fe4
#define G2S_GetBG2ScrPtr target_02091068
#define G2_GetBG3ScrPtr target_020910dc
#define G2S_GetBG3ScrPtr target_02091160
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LoadFile();
extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int OperatorDelete_02002878();
extern int UploadSpriteTilesToVram();
extern int CopyTilemapCells();
extern int UploadTilemapCells();
extern int DrawSpriteImageOnScreen();
extern int SetSpriteAnimationIndex();
extern int GetArrayElement16();
extern int FindBlockCEBKAndInit();
extern int GetSpriteFrameEntry();
extern int FindBlockCHARAndInit();
extern int SetAnimationWithSequence();
extern int G2_GetBG0ScrPtr();
extern int GetSubBg0ScreenBase();
extern int G2_GetBG1ScrPtr();
extern int GetSubBg1ScreenBase();
extern int G2_GetBG2ScrPtr();
extern int G2S_GetBG2ScrPtr();
extern int G2_GetBG3ScrPtr();
extern int G2S_GetBG3ScrPtr();
extern int MemCopy32();
extern int MI_UncompressLZ8();
extern int DestroyArray();

int  ConstructArray7(int a1)
{
  DestroyArray(a1, 7, 12, 0x200794cu);
  return a1;
}

u32 * DeleteResourceHolder_02008058(u32 *a1)
{
  int v2;

  *a1 = 0x20bffccu;
  v2 = a1[1];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[1] = 0;
  }
  OperatorDelete_02002878((int)a1);
  return a1;
}

u32 * DestructImageBufferB(u32 *a1)
{
  int v2;

  *a1 = 0x20bffccu;
  v2 = a1[1];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[1] = 0;
  }
  return a1;
}

void DoNothing_0200814c(void)
{
}

void DoNothing_02008150(void)
{
}

int  LoadSceneBackgroundCharData(int a1, u32 *a2, int a3, int a4)
{
  int v7;
  unsigned int v8;
  int v10;

  if ( a4 != 0 )
  {
    v7 = AllocWithFlags(*a2 >> 8, 0);
    MI_UncompressLZ8(a2, v7);
  }
  else
  {
    v8 = a2[2];
    v7 = AllocWithFlags(v8, 0);
    MemCopy32(a2, v7, v8);
  }
  v10 = 0;
  FindBlockCHARAndInit(v7, &v10);
  return UploadSpriteTilesToVram(a1, *(u32 *)(v10 + 20), a3, *(u32 *)(v10 + 16), v7);
}

void ConstructTilemap(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffecu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xau) = 0u;
    *(volatile u16 *)(arg0 + 0xcu) = 0u;
    *(volatile u16 *)(arg0 + 0xeu) = 0u;
    *(volatile u8 *)(arg0 + 0x10u) = 0u;
}

u32 * DestructTilemap(u32 *a1)
{
  int v2;

  *a1 = 0x20bffecu;
  v2 = a1[1];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[1] = 0;
  }
  return a1;
}

u32 * DeleteResourceHolder_02008c78(u32 *a1)
{
  int v2;

  *a1 = 0x20bffecu;
  v2 = a1[1];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[1] = 0;
  }
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  ReleaseTileBuffer(int a1)
{
  int v2;

  v2 = *(u32 *)(a1 + 4);
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    *(u32 *)(a1 + 4) = 0;
  }
  *(u16 *)(a1 + 8) = 0;
  *(u16 *)(a1 + 10) = 0;
  *(u16 *)(a1 + 12) = 0;
  return 0;
}

int  LoadTileResourceAt(int a1, int a2, int a3)
{
  return CopyTilemapCells(a1, a2, *(u32 *)(a3 + 4), 0, *(unsigned short *)(a3 + 8));
}

int  SetupBgWithResource(int a1, int a2, int a3, int a4, int a5)
{
  return CopyTilemapCells(a1, a2, *(u32 *)(a3 + 4), a4, a5);
}

int  GetTilemapCellAddressByIndex(int a1, int a2)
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

int  UploadBgLayers(int a1)
{
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;
  int v7;
  int v8;
  int v9;
  int v10;
  int v11;
  int v12;
  int v13;
  int v14;
  int v15;
  int v16;

  v2 = G2_GetBG0ScrPtr();
  v3 = UploadTilemapCells(a1, v2);
  v4 = G2_GetBG1ScrPtr(v3);
  v5 = UploadTilemapCells(a1 + 20, v4);
  v6 = G2_GetBG2ScrPtr(v5);
  v7 = UploadTilemapCells(a1 + 40, v6);
  v8 = G2_GetBG3ScrPtr(v7);
  v9 = UploadTilemapCells(a1 + 60, v8);
  v10 = GetSubBg0ScreenBase(v9);
  v11 = UploadTilemapCells(a1 + 80, v10);
  v12 = GetSubBg1ScreenBase(v11);
  v13 = UploadTilemapCells(a1 + 100, v12);
  v14 = G2S_GetBG2ScrPtr(v13);
  v15 = UploadTilemapCells(a1 + 120, v14);
  v16 = G2S_GetBG3ScrPtr(v15);
  return UploadTilemapCells(a1 + 140, v16);
}

int  ConstructArray8(int a1)
{
  DestroyArray(a1, 8, 20, 0x2008c44u);
  return a1;
}

void DestructSpriteImage(void)
{
}

int  GetSpriteImageCell(u32 *a1)
{
  if ( a1[7] != 0 )
    return a1[20];
  else
    return GetSpriteFrameEntry(a1[6], *(unsigned short *)a1);
}

int  ComputeSpriteAffinePosition(int result, char a2)
{
  int v2;
  int v3;

  v2 = a2 & 0x30;
  v3 = result;
  switch ( v2 )
  {
    case 16:
      return DrawSpriteImageOnScreen(result, 16, 0);
    case 32:
      return DrawSpriteImageOnScreen(result, 32, 0);
    case 48:
      if ( (*(u16 *)0x4000304u & 0x8000) >> 15 == 1 )
      {
        DrawSpriteImageOnScreen(result, 16, 0);
        return DrawSpriteImageOnScreen(v3, 32, -192 - *(unsigned char *)(v3 + 160));
      }
      else
      {
        DrawSpriteImageOnScreen(result, 32, 0);
        return DrawSpriteImageOnScreen(v3, 16, -192 - *(unsigned char *)(v3 + 160));
      }
    default:
      return result;
  }
}

int  ApplyIndexedResourceFrame(int a1)
{
  int result;
  int v3;

  result = *(u32 *)(a1 + 28);
  if ( result != 0 )
  {
    v3 = GetArrayElement16(result, 0);
    return SetAnimationWithSequence(a1 + 32, v3, *(u32 *)(a1 + 24));
  }
  return result;
}

int  SetAnimationIfChanged(int result, int a2)
{
  if ( a2 != *(short *)(result + 120) )
    return SetSpriteAnimationIndex(result, a2);
  return result;
}

void DoNothing_0200ac5c(void)
{
}

void CopyWordQuad(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
    u32 v4 = *(volatile u32 *)(arg1 + 8u);
    *(volatile u32 *)(arg0 + 8u) = v4;
    u32 v6 = *(volatile u32 *)(arg1 + 0xcu);
    *(volatile u32 *)(arg0 + 0xcu) = v6;
}

int  LoadCellBankFile(int a1, int a2, int a3)
{
  u32 *v5;
  int v6;
  int v7;

  v5 = (u32 *)LoadFile(a2, 0);
  v6 = (int)v5;
  if ( a3 != 0 )
  {
    v7 = AllocWithFlags(*v5 >> 8, 0);
    MI_UncompressLZ8(v6, v7);
    if ( v6 != 0 )
      FreeHeapLocked(v6);
    v6 = v7;
  }
  FindBlockCEBKAndInit(v6, a1);
  return v6;
}

int  LoadCellBankFromMemory(int a1, u32 *a2, int a3)
{
  int v5;
  unsigned int v6;

  if ( a3 != 0 )
  {
    v5 = AllocWithFlags(*a2 >> 8, 0);
    MI_UncompressLZ8(a2, v5);
  }
  else
  {
    v6 = a2[2];
    v5 = AllocWithFlags(v6, 0);
    MemCopy32(a2, v5, v6);
  }
  FindBlockCEBKAndInit(v5, a1);
  return v5;
}
