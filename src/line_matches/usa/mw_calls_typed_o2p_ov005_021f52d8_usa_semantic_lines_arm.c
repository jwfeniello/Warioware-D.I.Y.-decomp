/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferRecordButtons ov005_021f52d8_usa_semantic_lines
#define SortAndRefreshTransferRecordColumn target_021f5310_a2
#define SetTransferRecordActionButtons target_021f5a68_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
struct Data_func_ov005_021f5310_arg0 {
    u8 padding_0[9692];
    u8 field_25dc;
};
extern u8 target_021a2b90[];
extern void SortAndRefreshTransferRecordColumn(struct Data_func_ov005_021f5310_arg0 *, s32);
extern void SetTransferRecordActionButtons(void *, s32);

void RefreshTransferRecordButtons(void *arg0)

{
  SetTransferRecordActionButtons(arg0,1);
  if (*(int *)(((u8 *)((*(s32 *)target_021a2b90)) + 0xf8c)) == *(int *)(((u8 *)((*(s32 *)target_021a2b90)) + 0xf90))) {
    return;
  }
  SortAndRefreshTransferRecordColumn(arg0,*(int *)((*(s32 *)target_021a2b90) + 0xf90));
  return;
}

