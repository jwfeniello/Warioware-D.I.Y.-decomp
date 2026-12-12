/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeSubScreenFromLidClose main_02026d78_usa_loadtypes
#define FsSyncCall_ba88 target_0209bb10_a2
#define PM_SetLCDPower target_0209c234_a1
#define GX_DispOn target_0208fd80_a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char byte;
typedef int bool;
extern s32 FsSyncCall_ba88(s32, s32);
extern s32 PM_SetLCDPower(s32);
extern u8 target_04001000[];
extern void GX_DispOn(void);

int WakeSubScreenFromLidClose(int arg0)

{
  int iVar1;
  
  iVar1 = PM_SetLCDPower(1);
  if (!(iVar1 == 0)) {
    iVar1 = 1;
    *(byte *)(arg0 + 5) = *(byte *)(arg0 + 5) & ~0x10u;
    GX_DispOn();
    (*(u32 *)target_04001000) = (*(u32 *)target_04001000) | 0x10000;
    if (*(u8 *)(arg0 + 6) != '\0') {
      FsSyncCall_ba88(0,1);
    }
    if (*(u8 *)(arg0 + 7) != '\0') {
      FsSyncCall_ba88(1,1);
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

