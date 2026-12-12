/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitLidCallbacks main_02026910_usa_ghidra
#define InitLidState target_0202695c
#define SetByteFlagTrue target_02026df8
#define SetByteFlagFalse target_02026e04
#define InitOsTimerSubsystem target_0209b6b0
#define FreeToHeapA0B70_0209c3a8 target_0209c3a8
#define FreeToHeapA0B70_0209c3d8 target_0209c3d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef int code();
extern s32 InitLidState();
extern s32 SetByteFlagTrue();
extern s32 SetByteFlagFalse();
extern s32 InitOsTimerSubsystem();
extern s32 FreeToHeapA0B70_0209c3a8();
extern s32 FreeToHeapA0B70_0209c3d8();

int InitLidCallbacks(int arg0)

{
  int iVar1;
  
  InitOsTimerSubsystem();
  InitLidState(arg0);
  *(code **)(arg0 + 8) = SetByteFlagTrue;
  *(int *)(arg0 + 0xc) = arg0 + 4;
  *(code **)(arg0 + 0x14) = SetByteFlagFalse;
  *(int *)(arg0 + 0x18) = arg0 + 4;
  FreeToHeapA0B70_0209c3a8(arg0 + 8);
  iVar1 = FreeToHeapA0B70_0209c3d8(arg0 + 0x14);
  return iVar1;
}

