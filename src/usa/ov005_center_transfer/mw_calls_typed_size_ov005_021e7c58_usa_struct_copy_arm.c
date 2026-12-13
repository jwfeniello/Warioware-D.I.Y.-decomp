/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferRestoreStateAndReset ov005_021e7c58_usa_struct_copy
#define CheckTransferSecondaryDoneAndFlag target_021fffd8_a1
#define ValidateTransferArchive target_022013c0_a2
#define RestoreTransferState target_021e6ec4_a1
#define ResetTransferRecordStatistics target_02202a14_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

struct Data_func_ov005_021e6ec4_arg0 {
    u8 padding_0[9748];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
};
struct Data_func_ov005_021e7c58_arg0_field28e7c {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov005_021e7c58_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[40];
    u32 field_25b8;
    u8 padding_25bc[92];
    u32 field_2618;
    u8 padding_261c[157792];
    struct Data_func_ov005_021e7c58_arg0_field28e7c * field_28e7c;
};
extern s32 CheckTransferSecondaryDoneAndFlag(void *);
extern s32 ValidateTransferArchive(s32, s32);
extern u8 target_02204fa0[];
extern void RestoreTransferState(struct Data_func_ov005_021e6ec4_arg0 *);
extern void ResetTransferRecordStatistics(void *, void **);

void TransferRestoreStateAndReset(struct Data_func_ov005_021e7c58_arg0 *arg0)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  arg0->field_2618 = arg0->field_28e7c->field_64;
  iVar2 = CheckTransferSecondaryDoneAndFlag(arg0);
  bVar3 = iVar2 == 0;
  if (bVar3) {
    iVar2 = *(int *)(arg0->field_28e7c->padding_0 + 0x5c);
    if (iVar2 == 3) {
      iVar2 = ValidateTransferArchive((int)arg0,arg0->field_25b8);
      if (iVar2 == 0) {
        arg0[1].padding_0[0xc] = '\x01';
      }
      else {
        ResetTransferRecordStatistics(arg0,(void **)arg0->field_25b8);
      }
      RestoreTransferState((struct Data_func_ov005_021e6ec4_arg0 *)arg0);
      { typedef struct { u32 x; u32 y; } Pair; *(Pair *)(&arg0->field_2588) = *(const Pair *)(target_02204fa0 + 0xdc8); }
      return;
    }
  }
  return;
}
