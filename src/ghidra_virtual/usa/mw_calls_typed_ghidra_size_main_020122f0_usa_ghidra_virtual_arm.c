/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapWidgetListEntries main_020122f0_usa_ghidra_virtual
#define GetEntryAt target_0201168c
#define CopyWidgetVector target_020113c4
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define UpdateTimerDelta target_0201139c
#define SwapListNodes target_0201147c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef int code();
extern M2C_UNK * CopyWidgetVector();
extern void * GetEntryAt();
extern void ** DestroyVectorStorage_02001dd4();
extern void UpdateTimerDelta();
extern void SwapListNodes();

void SwapWidgetListEntries(undefined *arg0)

{
  undefined *puVar1;
  int *piVar2;
  uint arg1;
  undefined auStack_18 [12];
  
  for (arg1 = 0; arg1 < *(uint *)(arg0 + 0xcc); arg1 = arg1 + 1) {
    puVar1 = GetEntryAt(arg0,arg1);
    if ((puVar1 != (undefined *)0x0) &&
       (piVar2 = (int *)GetEntryAt(arg0,arg1), piVar2 != (int *)0x0)) {
      (**(code **)(*piVar2 + 4))(piVar2);
    }
  }
  UpdateTimerDelta(arg0 + 200);
  CopyWidgetVector(auStack_18,arg0 + 200);
  SwapListNodes(auStack_18,arg0 + 200);
  DestroyVectorStorage_02001dd4(auStack_18);
  return;
}

