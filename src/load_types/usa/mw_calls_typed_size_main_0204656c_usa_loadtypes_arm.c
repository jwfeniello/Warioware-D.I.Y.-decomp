/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupTextRowWindows main_0204656c_usa_loadtypes
#define SetTextRowWindows target_02046700_a5
#define FX_Sqrt target_0208f6f8_a1
#define ClearTextRowBuffer target_0204645c_a1
#define SetScanlineWindowBounds target_0204674c_a5
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;
extern s32 SetTextRowWindows(s32, s32, s32, s32, u16);
extern s32 FX_Sqrt(s32);
extern void ClearTextRowBuffer(void *);
extern void SetScanlineWindowBounds(void *, s32, s32, s32, u16);

void SetupTextRowWindows(void *arg0,int arg1,int arg2,ushort arg3,ushort arg4,ushort arg5)

{
  uint uVar1;
  int iVar2;
  int arg1_00;
  int iVar3;
  ushort arg4_00;
  
  if (0 == arg5) {
    SetTextRowWindows((int)arg0,arg1,arg2,(uint)arg3,arg4);
  }
  else {
    ClearTextRowBuffer(arg0);
    uVar1 = (uint)arg5;
    arg1_00 = 0;
    iVar3 = arg4 - uVar1;
    while ((int)(uint)arg4 > arg1_00) {
      arg4_00 = arg3;
      if (arg1_00 > iVar3) {
        iVar2 = arg1_00 - iVar3;
        iVar2 = FX_Sqrt((uVar1 * uVar1 - iVar2 * iVar2) * 0x1000);
        arg4_00 = (arg3 - arg5) + ((int)(iVar2 + ((uint)(iVar2 >> 0xb) >> 0x14)) >> 0xc);
      }
      SetScanlineWindowBounds(arg0,arg1_00,arg1,arg2,arg4_00);
      arg1_00 = arg1_00 + 1;
    }
  }
  return;
}

