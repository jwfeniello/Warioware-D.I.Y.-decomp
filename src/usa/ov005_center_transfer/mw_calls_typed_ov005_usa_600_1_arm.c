/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckFlag10Condition ov005_022028e4_usa_typed
#define CheckFlag20Condition ov005_02202898_usa_typed
#define CheckScenePromptState ov005_02203548_usa_typed
#define IsTransferPromptChoiceActive ov005_02201324_usa_typed
#define IsScenePromptReady ov005_02201358_usa_typed
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferStateReady target_02200448
#define UpdateTransferPromptChoice target_022004ac
#define IsTransferPromptIdle target_022012ec
#define IsTransferIdleFlagClear target_0220286c
#define IsTransferIdleFlagSet target_022028b8
#define IsTransferPromptFinished target_02203400
/* NAMES END */
typedef unsigned int u32;

extern int MarkTransferPromptRequestAndCheckIdle();
extern int IsTransferStateReady();
extern int UpdateTransferPromptChoice();
extern int IsTransferPromptIdle();
extern int target_02201324();
extern int IsTransferIdleFlagClear();
extern int IsTransferIdleFlagSet();
extern int IsTransferPromptFinished();

int  CheckFlag10Condition(void *a1)
{
  if ( (*((u32 *)a1 + 41498) & 0x10) != 0 )
    return IsTransferIdleFlagSet(a1);
  else
    return 0;
}

int  CheckFlag20Condition(void *a1)
{
  if ( (*((u32 *)a1 + 41498) & 0x20) != 0 )
    return IsTransferIdleFlagClear(a1);
  else
    return 1;
}

int  CheckScenePromptState(void *a1)
{
  if ( MarkTransferPromptRequestAndCheckIdle(a1) != 0 )
    return IsTransferPromptFinished(a1);
  else
    return 1;
}

int  IsTransferPromptChoiceActive(void *a1)
{
  if ( UpdateTransferPromptChoice(a1, 1, 1) != 0 )
    return 1;
  else
    return IsTransferStateReady(a1, 1, 1);
}

int  IsScenePromptReady(void *a1)
{
  if ( IsTransferPromptIdle((int)a1) != 0 )
    return 1;
  else
    return target_02201324(a1);
}

