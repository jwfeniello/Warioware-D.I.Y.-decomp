/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdShowControl main_0204c4ec_usa_call
#define SetEventObjectSprites main_0204f4ac_usa_body
#define SetControlVisibility target_0200ea20
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetControlVisibility();
extern int ReadScriptBoolean();

int  ScriptCmdShowControl(int a1, int a2, int a3, int a4)
{
  char v6[4];
  int v7;

  v7 = a4;
  if ( a2 != 0 )
  {
    v6[0] = 1;
    ReadScriptBoolean(a1, v6, 0x21cc99cu);
    SetControlVisibility(a2, v6[0]);
  }
  return 1;
}

u32 * SetEventObjectSprites(u32 *result, char a2, int a3, int a4, int a5)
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
