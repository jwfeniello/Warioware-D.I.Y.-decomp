/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
/* NAMES END */

typedef unsigned char u8;

typedef int bool;
extern u8 target_02255734[];
extern void DWCi_ChangeScene();
extern void target_02231ecc();

void ov030_02231f78_usa_ghidra(void)

{
  (*(u8 *)target_02255734) = (*(u8 *)target_02255734) + 1;
  if ((*(u8 *)target_02255734) < 0x78) {
    return;
  }
  DWCi_ChangeScene(target_02231ecc);
  return;
}

