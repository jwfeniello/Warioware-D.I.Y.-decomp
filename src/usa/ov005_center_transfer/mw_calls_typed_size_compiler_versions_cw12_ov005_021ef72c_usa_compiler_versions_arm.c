/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRecordValue ov005_021ef72c_usa_compiler_versions
#define GetTransferRecordInPair target_021ed528
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern u8 target_021a2b80[];
extern u8 target_021a2bd0[];
extern void * GetTransferRecordInPair();

void UpdateTransferRecordValue(int arg0,undefined *arg1,undefined *arg2)

{
  undefined *puVar1;
  
  if (arg0 != 1) {
    return;
  }
  if (*(int *)(*(int *)arg1 + 4) == 7) {
    puVar1 = GetTransferRecordInPair((int)arg2,(*(s32 *)target_021a2b80),(*(s32 *)target_021a2bd0));
    *(undefined4 *)(puVar1 + 0xc) = *(undefined4 *)(*(int *)arg1 + 8);
    return;
  }
  return;
}

