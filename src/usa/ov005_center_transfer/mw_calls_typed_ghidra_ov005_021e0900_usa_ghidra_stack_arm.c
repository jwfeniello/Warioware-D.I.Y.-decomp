/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownTransferScene ov005_021e0900_usa_ghidra_stack
#define FreeHeapLocked target_0200274c
#define gSound target_020ca010
#define gMpMgr target_021a2b34
#define PlaySoundEffectAlt target_02005bb0
#define SetMasterVolume target_0200620c
#define ShutDownMpSession target_0201db08
#define CallSceneManagerFunc0202c1a4 target_020402b8
#define ReleaseTransferSceneResources target_021e0aa8
#define InspectRelease target_021e3c58
#define ClearSceneSlots target_021e3e18
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern u8 target_020c0b78[];
extern u8 gSound[];
extern u8 target_0219f010[];
extern u8 gMpMgr[];
extern void FreeHeapLocked();
extern void PlaySoundEffectAlt();
extern void SetMasterVolume();
extern void ShutDownMpSession();
extern void CallSceneManagerFunc0202c1a4();
extern void ReleaseTransferSceneResources();
extern void InspectRelease();
extern void ClearSceneSlots();

void ShutdownTransferScene(undefined *arg0)

{
  InspectRelease(arg0);
  PlaySoundEffectAlt(arg0 + 0x4bb80,0xf);
  SetMasterVolume((undefined *)((u32)gSound),(*(s32 *)(target_0219f010+0xdc)),0);
  ShutDownMpSession((*(u32 * *)gMpMgr));
  CallSceneManagerFunc0202c1a4((int)(arg0 + 0x191f4));
  ClearSceneSlots(arg0);
  if (*(int *)(arg0 + 0x39fac) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x39fac) = 0;
  }
  if (*(int *)(arg0 + 0x39fb0) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x39fb0) = 0;
  }
  if ((*(s32 *)target_020c0b78) == 3) {
    ReleaseTransferSceneResources();
    return;
  }
  return;
}

