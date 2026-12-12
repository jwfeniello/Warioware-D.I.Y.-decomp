/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSelectedRecordTempo ov007_021e38dc_usa_lines
#define InitTempoTiming target_020346e8
#define OpenSelectedRecordSlot target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define UpdateSceneControls_021e3714 target_021e3714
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
extern void ScrollSelectedRecordIntoView();
extern void ComputePlaybackTempoStep();

void RefreshSelectedRecordTempo(undefined *arg0,int arg1,int arg2,int arg3)

{
  int iVar1;
  
  if (*(int *)(arg0 + 0x11f38) != 2) {
    *(int *)(arg0 + 0x11c40) = *(int *)(arg0 + 0x11c40) + -1;
  }
  if (*(int *)(arg0 + 0x11c40) < 0) {
    *(undefined4 *)(arg0 + 0x11c40) = 0;
    InitTempoTiming(arg0 + 0x11f14,0);
    return;
  }
  iVar1 = OpenSelectedRecordSlot(arg0,*(int *)(arg0 + *(int *)(arg0 + 0x11c40) * 4 + 0x11c44),
                              (int)(arg0 + 0x11000),arg3);
  if (!(iVar1 == 0)) {
    DrawRecordCardLabels(arg0);
    *(uint *)(arg0 + 0x11f18) = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x100);
    if (*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101) == 0xffffffff) {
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

