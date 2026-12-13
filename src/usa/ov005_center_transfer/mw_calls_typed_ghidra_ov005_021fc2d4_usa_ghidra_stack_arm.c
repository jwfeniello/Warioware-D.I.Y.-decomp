/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferPromptIdle ov005_021fc2d4_usa_ghidra_stack
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define HasValidTransferSelection target_021fff88
#define CheckScenePromptState target_02203548
#define GetTransferStateByte target_0201dc54
#define gMpMgr target_021a2b34
#define UpdateTransferPromptWidgetState target_021fc050
#define InvokeTransferStateCallback target_021fc198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char uchar;
typedef int bool;
typedef unsigned char undefined;
extern s32 MarkTransferPromptRequestAndCheckIdle();
extern s32 HasValidTransferSelection();
extern s32 CheckScenePromptState();
extern u8 GetTransferStateByte();
extern u8 gMpMgr[];
extern void UpdateTransferPromptWidgetState();
extern void InvokeTransferStateCallback();

void UpdateTransferPromptIdle(undefined *arg0)

{
  uchar uVar1;
  int iVar2;
  
  iVar2 = MarkTransferPromptRequestAndCheckIdle();
  if (iVar2 == 0) {
    return;
  }
  if (*(int *)(arg0 + 0x2588) != 0) {
    if (arg0[0x2551] == '\0') {
      return;
    }
    iVar2 = CheckScenePromptState(arg0);
    if (iVar2 != 0) {
      return;
    }
    uVar1 = GetTransferStateByte((*(u32 * *)gMpMgr));
    if (uVar1 != '\0') {
      return;
    }
    iVar2 = HasValidTransferSelection(arg0);
    if (iVar2 != 0) {
      return;
    }
    InvokeTransferStateCallback(arg0);
  }
  UpdateTransferPromptWidgetState(arg0);
  return;
}

