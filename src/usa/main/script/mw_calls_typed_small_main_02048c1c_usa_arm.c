/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMissLabel main_02048c1c_usa_call
#define ChooseScriptButton0 main_0204d160_usa_body
#define LoadScriptHandTiles main_0204d1b0_usa_call
#define DestructEventObject main_0204d470_usa_call
#define StartNextLesson main_0204ec60_usa_call
#define DeleteEventObject main_0204f664_usa_call
#define ArraySetElement main_0204f73c_usa_call
#define ArrayNew main_0204f760_usa_call
#define ArrayLength main_0204f800_usa
#define ArrayInsertSorted main_0204f8d0_usa_call
#define ArrayRemoveAt main_0204f924_usa_call
#define ArrayDeleteAt main_0204f97c_usa_call
#define ArrayClear main_0204fb0c_usa_call
#define TableNew main_0204fbf4_usa_call
#define TableRemove main_0204fdb0_usa_call
#define TableLookup main_0204fe2c_usa_call
#define MD5Digest main_0204ff9c_usa_call
#define ArrayNth target_0204f808
#define ArraySearch target_0204f9c8
#define gsimalloc target_020511fc
#define OperatorDelete_02002878 target_02002878
#define UploadSpriteTilesToVram target_020087c8
#define GetSpriteTileNumber target_0200aa84
#define StartTutorial target_02034cdc
#define ResumeTutorialScript target_02046d6c
#define ReadScriptU8 target_0204c6d4
#define RestartEventScript target_0204eca4
#define ArrayFreeElement target_0204f6e8
#define ArrayInsertAt target_0204f84c
#define mybsearch target_0204fb90
#define TableNew2 target_0204fc1c
#define MD5Print target_0204ff40
#define MD5Init target_0208766c
#define MD5Update target_02087678
#define MD5Final target_02087684
#define MemCopyBytes target_020a8c44
#define MemMove target_020a8c64
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int UploadSpriteTilesToVram();
extern int GetSpriteTileNumber();
extern int StartTutorial();
extern int ResumeTutorialScript();
extern int ReadScriptU8();
extern int RestartEventScript();
extern int ArrayFreeElement();
extern int target_0204f800();
extern int ArrayNth();
extern int ArrayInsertAt();
extern int target_0204f924();
extern int target_0204f97c();
extern int ArraySearch();
extern int mybsearch();
extern int TableNew2();
extern int MD5Print();
extern int gsimalloc();
extern int MD5Init();
extern int MD5Update();
extern int MD5Final();
extern int MemCopyBytes();
extern int MemMove();
extern int _s32_div_f();

int  ScriptCmdMissLabel(int a1, int a2, int a3, int a4)
{
  u8 v6[4];
  int v7;

  v7 = a4;
  v6[0] = 0;
  ReadScriptU8(a1, v6, 0x21cc99cu);
  *(u8 *)(a1 + 214) = v6[0];
  return 1;
}

u32 ChooseScriptButton0(void)
{
    *(volatile u32 *)0x21cc9dcu = 0u;
    *(volatile u32 *)(0x21cc9dcu + 4u) = 0u;
    return 0u;
}

int  LoadScriptHandTiles(int a1, int a2, int a3, int a4)
{
  int v6;

  v6 = GetSpriteTileNumber((unsigned short *)(*(u32 *)(a1 + 288) + 200), a2, a3, a4);
  return UploadSpriteTilesToVram(56, *(u32 *)(a1 + 236) + (a2 << 10), v6 << 7, 1024, 0);
}

void DestructEventObject(void)
{
}

int  StartNextLesson(int a1, int a2)
{
  StartTutorial(
    (int *)0x21cc990u,
    *((u32 *)0x21cc990u + 56),
    *((u32 *)0x21cc990u + 57),
    *((u32 *)0x21cc990u + 58) + 1);
  ResumeTutorialScript(a1 + 48464);
  return RestartEventScript(a1, a2);
}

int  DeleteEventObject(int a1)
{
  OperatorDelete_02002878(a1);
  return a1;
}

int  ArraySetElement(int a1, int a2, int a3)
{
  int v5;

  v5 = ArrayNth(a1, a3);
  return MemCopyBytes(v5, a2, *(u32 *)(a1 + 8));
}

u32 * ArrayNew(int a1, int a2, int a3)
{
  u32 *v6;
  int v7;
  int v8;

  v6 = (u32 *)gsimalloc(24);
  if ( a2 == 0 )
    a2 = 8;
  v7 = 0;
  *v6 = 0;
  v6[1] = a2;
  v6[2] = a1;
  v6[3] = a2;
  v6[4] = a3;
  v8 = v6[1];
  if ( v8 != 0 )
    v7 = gsimalloc(v8 * v6[2]);
  v6[5] = v7;
  return v6;
}

u32 ArrayLength(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

int  ArrayInsertSorted(int *a1, int a2, int a3)
{
  int v5;
  int v6;
  u8 v8[4];

  v5 = mybsearch(a2, a1[5], *a1, a1[2], a3, v8);
  v6 = _s32_div_f(v5 - a1[5], a1[2]);
  return ArrayInsertAt(a1, a2, v6);
}

int  ArrayRemoveAt(int *a1, int a2)
{
  int v4;
  int v5;
  int v6;
  int result;

  v4 = *a1 - 1;
  if ( a2 < v4 )
  {
    v5 = ArrayNth(a1, a2);
    v6 = ArrayNth(a1, a2 + 1);
    MemMove(v5, v6, a1[2] * (v4 - a2));
  }
  result = *a1 - 1;
  *a1 = result;
  return result;
}

int  ArrayDeleteAt(int *a1, int a2)
{
  ArrayFreeElement((int)a1);
  return target_0204f924(a1, a2);
}

int  ArrayClear(int *a1)
{
  int result;
  int i;

  result = target_0204f800((int)a1);
  for ( i = result - 1; i >= 0; --i )
    result = target_0204f97c(a1, i);
  return result;
}

int  TableNew(int a1, int a2, int a3, int a4, int a5)
{
  return TableNew2(a1, a2, 4, a3, a4, a5);
}

int  TableRemove(int a1, int a2)
{
  int v5;
  int v6;

  if ( a1 == 0 )
    return 0;
  v5 = (*(int ( **)(int, u32))(a1 + 12))(a2, *(u32 *)(a1 + 4));
  v6 = ArraySearch(*(int **)(*(u32 *)a1 + 4 * v5), a2, *(u32 *)(a1 + 16), 0, 0);
  if ( v6 == -1 )
    return 0;
  target_0204f97c(*(int **)(*(u32 *)a1 + 4 * v5), v6);
  return 1;
}

int  TableLookup(int a1, int a2)
{
  int v5;
  int v6;

  if ( a1 == 0 )
    return 0;
  v5 = (*(int ( **)(int, u32))(a1 + 12))(a2, *(u32 *)(a1 + 4));
  v6 = ArraySearch(*(int **)(*(u32 *)a1 + 4 * v5), a2, *(u32 *)(a1 + 16), 0, 0);
  if ( v6 == -1 )
    return 0;
  else
    return ArrayNth(*(int **)(*(u32 *)a1 + 4 * v5), v6);
}

int  MD5Digest(int a1, int a2, int a3)
{
  u8 v7[16];
  u8 v8[88];

  MD5Init(v8);
  MD5Update(v8, a1, a2);
  MD5Final(v7, v8);
  return MD5Print((int)v7, a3);
}
