/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordSlotAndStartPlayback ov007_021e0d60_usa_relations
#define OpenSelectedRecordSlot target_021e2be8
#define PlaySoundEffect target_02005ba4
#define InitTempoTiming target_020346e8
#define HandleRecordLabelTouch target_021e0e78
#define HideBgLayers_021e2bb4 target_021e2bb4
#define DrawRecordCardLabels target_021e30b0
#define ComputePlaybackTempoStep target_021e40bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 OpenSelectedRecordSlot();
extern void PlaySoundEffect();
extern void InitTempoTiming();
extern void HandleRecordLabelTouch();
extern void HideBgLayers_021e2bb4();
extern void DrawRecordCardLabels();
extern void ComputePlaybackTempoStep();

void OpenRecordSlotAndStartPlayback(undefined *arg0,undefined *arg1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(arg0 + 72000) + ((byte)arg1[0xbc] - 0x26);
  if (iVar1 >= *(int *)(arg0 + 0x11384)) {
    return;
  }
  for (iVar2 = 0; iVar2 < *(int *)(arg0 + 0x11384); iVar2 = iVar2 + 1) {
    if (*(int *)(arg0 + iVar2 * 4 + 0x11c44) == iVar1) {
      *(int *)(arg0 + 0x11c40) = iVar2;
    }
  }
  if ('\0' != arg0[0x19050]) {
    return;
  }
  PlaySoundEffect(arg0 + 0xf350,5);
  HideBgLayers_021e2bb4(arg0);
  iVar1 = OpenSelectedRecordSlot(arg0,*(int *)(arg0 + *(int *)(arg0 + 0x11c40) * 4 + 0x11c44));
  if (0 != iVar1) {
    DrawRecordCardLabels(arg0);
    *(uint *)(arg0 + 0x11f18) = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x100);
    if (0xffffffff == *(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101)) {
      iVar1 = 0x78;
    }
    else {
      iVar1 = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101) * 10 + 0x3c;
    }
    *(int *)(arg0 + 0x11f1c) = iVar1;
    InitTempoTiming(arg0 + 0x11f14,0);
    ComputePlaybackTempoStep(arg0);
  }
  HandleRecordLabelTouch(arg0,arg1);
  *(undefined4 *)(arg0 + 0x11f30) = 0;
  return;
}

