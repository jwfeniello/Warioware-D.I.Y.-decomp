/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferPromptState ov005_021fc144_usa_ghidra_stack
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define CheckScenePromptState target_02203548
#define UpdateTransferPromptWidgetState target_021fc050
#define InvokeTransferStateCallback target_021fc198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
extern s32 MarkTransferPromptRequestAndCheckIdle();
extern s32 CheckScenePromptState();
extern void UpdateTransferPromptWidgetState();
extern void InvokeTransferStateCallback();

void UpdateTransferPromptState(undefined *arg0)

{
  int iVar1;
  
  iVar1 = MarkTransferPromptRequestAndCheckIdle();
  if (iVar1 == 0) {
    return;
  }
  if (*(int *)(arg0 + 0x2588) != 0) {
    if (arg0[0x2551] == '\0') {
      return;
    }
    iVar1 = CheckScenePromptState(arg0);
    if (iVar1 != 0) {
      return;
    }
    InvokeTransferStateCallback(arg0);
  }
  UpdateTransferPromptWidgetState(arg0);
  return;
}

