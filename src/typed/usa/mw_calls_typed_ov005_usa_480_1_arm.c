/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferPromptState ov005_021fc1f4_usa_typed
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferPromptIdle target_022012ec
#define CheckScenePromptState target_02203548
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int MarkTransferPromptRequestAndCheckIdle();
extern int IsTransferPromptIdle();
extern int CheckScenePromptState();
extern void target_021f2db0();

int  CheckTransferPromptState(void *a1)
{
  if ( MarkTransferPromptRequestAndCheckIdle(a1) == 0 )
    return 1;
  if ( *((u8 *)a1 + 9553) == 0 )
    return 1;
  if ( *(u8 *)((*(u32 *)0x21a2b90u) + 7568) != 0 )
  {
    target_021f2db0(a1, 1);
    return 1;
  }
  else if ( CheckScenePromptState(a1) != 0 )
  {
    return 1;
  }
  else
  {
    return IsTransferPromptIdle((int)a1);
  }
}

