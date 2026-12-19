/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
/* NAMES END */

typedef unsigned char u8;

typedef int bool;
extern u8 target_02255788[];
extern void DWCi_ChangeScene();
extern void target_0223ada8();

void ov030_0223ae54_usa_ghidra(void)

{
  (*(u8 *)target_02255788) = (*(u8 *)target_02255788) + 1;
  if ((*(u8 *)target_02255788) < 0x78) {
    return;
  }
  DWCi_ChangeScene(target_0223ada8);
  return;
}

