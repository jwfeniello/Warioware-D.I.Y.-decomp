/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_GetPhase target_020856c0
#define SearchAround target_0220e254
#define SearchDifferentChannel target_0220e340
#define SearchStealth target_0220e468
#define DWCi_AC_GetMemPtr target_0220c9b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;

extern s32 WCM_GetPhase();
extern u32 target_0220ca70();
extern u8 target_0220e204();
extern u8 SearchAround();
extern u8 SearchDifferentChannel();
extern u8 SearchStealth();
extern u8 target_0220e64c();
extern void * DWCi_AC_GetMemPtr();

int ov030_0220dfc4_usa_connection_state(void)

{
  byte bVar1;
  undefined *arg0;
  int uVar2;
  int iVar3;
  
  arg0 = DWCi_AC_GetMemPtr(0x10);
  uVar2 = target_0220ca70();
  iVar3 = WCM_GetPhase();
  if (uVar2 == 2 && iVar3 == 3) {
    bVar1 = target_0220e204(arg0);
    uVar2 = (uint)bVar1;
  }
  else if (uVar2 == 6) {
    bVar1 = target_0220e64c(arg0,uVar2);
    uVar2 = (uint)bVar1;
  }
  else if (iVar3 == 3 || iVar3 == 6) {
    bVar1 = target_0220e64c(arg0,uVar2);
    uVar2 = (uint)bVar1;
    if (uVar2 != 7) {
      if (uVar2 == 3) {
        bVar1 = SearchAround(arg0);
        uVar2 = (uint)bVar1;
      }
      else if (uVar2 == 4) {
        bVar1 = SearchDifferentChannel(arg0);
        uVar2 = (uint)bVar1;
      }
      else if (uVar2 == 5) {
        bVar1 = SearchStealth(arg0);
        uVar2 = (uint)bVar1;
      }
    }
  }
  return uVar2;
}
