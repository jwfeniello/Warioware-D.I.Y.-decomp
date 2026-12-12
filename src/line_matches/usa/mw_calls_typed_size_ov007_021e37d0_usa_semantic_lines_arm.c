/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRecordPlaybackOrder ov007_021e37d0_usa_semantic_lines
#define UpdateSceneControls_021e3714 target_021e3714
#define OpenSelectedRecordSlot target_021e2be8
#define InitTempoTiming target_020346e8
#define DrawRecordCardLabels target_021e30b0
#define BuildRecordPlayOrder target_021e3be4
#define ScrollSelectedRecordIntoView target_021e3f40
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
extern void InitTempoTiming();
extern void DrawRecordCardLabels();
extern void UpdateSceneControls_021e3714();
extern void BuildRecordPlayOrder();
extern void ScrollSelectedRecordIntoView();
extern void ComputePlaybackTempoStep();

void RefreshRecordPlaybackOrder(undefined *arg0)

{
  int iVar1;
  
  *(undefined4 *)(arg0 + 0x11f30) = 0xb4000;
  if (!(2 == *(int *)(arg0 + 0x11f38))) {
    *(int *)(arg0 + 0x11c40) = *(int *)(arg0 + 0x11c40) + 1;
  }
  else {
    *(undefined4 *)(arg0 + 0x11f30) = 0;
  }
  if (*(int *)(arg0 + 0x11c40) >= *(int *)(arg0 + 0x11384)) {
    if (0 == *(int *)(arg0 + 0x11f38)) {
      UpdateSceneControls_021e3714(arg0);
      *(undefined4 *)(arg0 + 0x11f30) = 0;
    }
    *(undefined4 *)(arg0 + 0x11c40) = 0;
    BuildRecordPlayOrder(arg0,arg0[0x11f3c]);
  }
  iVar1 = OpenSelectedRecordSlot(arg0,*(int *)(arg0 + *(int *)(arg0 + 0x11c40) * 4 + 0x11c44));
  if (!(0 == iVar1)) {
    DrawRecordCardLabels(arg0);
    *(uint *)(arg0 + 0x11f18) = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x100);
    if (0xffffffff == *(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101)) {
      iVar1 = 0x78;
    }
    else {
      iVar1 = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101) * 10 + 0x3c;
    }
    *(int *)(arg0 + 0x11f1c) = iVar1;
    ComputePlaybackTempoStep(arg0);
  }
  else {
    UpdateSceneControls_021e3714(arg0);
  }
  InitTempoTiming(arg0 + 0x11f14,0);
  ScrollSelectedRecordIntoView(arg0);
  return;
}

