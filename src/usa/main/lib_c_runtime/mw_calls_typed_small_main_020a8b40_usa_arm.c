/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetStreamPosition_020a8b40 main_020a8b40_usa_call
#define DestructAndReturnSelf_020a8cb0 main_020a8cb0_usa_call
#define FileReadChecked main_020aae6c_usa_call
#define WriteToMemoryStream main_020aae98_usa_call
#define SetGlobal020c8370 main_020ab248_usa
#define Wcslen main_020ad12c_usa_body
#define DoNothing_020b1760 main_020b1760_usa_call
#define FreeAndReturnSelf_020b17e4 main_020b17e4_usa_call
#define DoNothing_020b17f8 main_020b17f8_usa_call
#define GetTypeInfoIfMatch main_020b17fc_usa_call
#define FreeOwnedPointer main_020b1874_usa_call
#define FreeAndReturnSelf_020b1894 main_020b1894_usa_call
#define DoNothing_020b18a8 main_020b18a8_usa_call
#define GetField04 main_020b18ac_usa_call
#define DestroyMemberAt4_020b1ed0 main_020b1ed0_usa_call
#define DestroyAndFree_020b1ee8 main_020b1ee8_usa_call
#define DestroyMemberAt4_020b1f08 main_020b1f08_usa_call
#define DestroyAndFree_020b1f20 main_020b1f20_usa_call
#define DestroyMemberAt4_020b1f40 main_020b1f40_usa_call
#define DestroyAndFree_020b1f58 main_020b1f58_usa_call
#define DestroyExceptionHolder target_020b1834
#define OperatorDelete_02002878 target_02002878
#define OperatorDeleteArray target_02002884
#define fwrite target_020a8200
#define fseek target_020a8a14
#define MemCopyBytes target_020a8c44
#define __fill_mem target_020a8d5c
#define IsTypeInfoEqual target_020b6080
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int OperatorDeleteArray();
extern int fwrite();
extern int fseek();
extern int MemCopyBytes();
extern int __fill_mem();
extern int DestroyExceptionHolder();
extern int IsTypeInfoEqual();

int  ResetStreamPosition_020a8b40(int a1)
{
  *(u8 *)(a1 + 13) = 0;
  fseek((int *)a1, 0, 0);
  *(u8 *)(a1 + 13) = 0;
  return 0;
}

int  DestructAndReturnSelf_020a8cb0(int a1)
{
  __fill_mem();
  return a1;
}

int  FileReadChecked(int a1, int a2, int a3)
{
  int v3;

  v3 = a1;
  if ( a3 != fwrite(a2, 1, a3, a1) )
    return 0;
  return v3;
}

int  WriteToMemoryStream(int *a1, char *a2, int a3)
{
  int v4;
  unsigned int v6;
  int v7;

  v4 = a1[2];
  v6 = a1[1];
  v7 = *a1;
  if ( v4 + a3 > v6 )
    a3 = v6 - v4;
  MemCopyBytes((u8 *)(v7 + v4), a2, a3);
  a1[2] += a3;
  return 1;
}

void SetGlobal020c8370(u32 arg0)
{
    *(volatile u32 *)0x20c8370u = arg0;
}

int  Wcslen(unsigned short *a1)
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

void DoNothing_020b1760(void)
{
}

int  FreeAndReturnSelf_020b17e4(int a1)
{
  OperatorDelete_02002878(a1);
  return a1;
}

void DoNothing_020b17f8(void)
{
}

int  GetTypeInfoIfMatch(int a1, int a2)
{
  if ( IsTypeInfoEqual(a2, 0x20c84c0u) != 0 )
    return a1 + 12;
  else
    return 0;
}

int * FreeOwnedPointer(int *a1)
{
  int v2;

  v2 = *a1;
  if ( v2 != 0 )
    OperatorDeleteArray(v2);
  return a1;
}

int  FreeAndReturnSelf_020b1894(int a1)
{
  OperatorDelete_02002878(a1);
  return a1;
}

void DoNothing_020b18a8(void)
{
}

u32 GetField04(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    return v0;
}

int  DestroyMemberAt4_020b1ed0(int a1)
{
  DestroyExceptionHolder(a1 + 4);
  return a1;
}

int  DestroyAndFree_020b1ee8(int a1)
{
  DestroyExceptionHolder(a1 + 4);
  OperatorDelete_02002878(a1);
  return a1;
}

int  DestroyMemberAt4_020b1f08(int a1)
{
  DestroyExceptionHolder(a1 + 4);
  return a1;
}

int  DestroyAndFree_020b1f20(int a1)
{
  DestroyExceptionHolder(a1 + 4);
  OperatorDelete_02002878(a1);
  return a1;
}

int  DestroyMemberAt4_020b1f40(int a1)
{
  DestroyExceptionHolder(a1 + 4);
  return a1;
}

int  DestroyAndFree_020b1f58(int a1)
{
  DestroyExceptionHolder(a1 + 4);
  OperatorDelete_02002878(a1);
  return a1;
}
