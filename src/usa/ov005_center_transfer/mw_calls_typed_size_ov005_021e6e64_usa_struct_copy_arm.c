/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferDoneAndRestore ov005_021e6e64_usa_struct_copy
#define CheckTransferDoneAndFlag target_021fffb4_a1
#define RestoreTransferState target_021e6ec4_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;

struct Data_func_ov005_021e6e64_arg0_field28e7c {
    u8 padding_0[24];
    u32 field_18;
};
struct Data_func_ov005_021e6e64_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[136];
    u32 field_2618;
    u8 padding_261c[157792];
    struct Data_func_ov005_021e6e64_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021e6ec4_arg0 {
    u8 padding_0[9748];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
};
extern s32 CheckTransferDoneAndFlag(void *);
extern u8 target_02204fa0[];
extern void RestoreTransferState(struct Data_func_ov005_021e6ec4_arg0 *);

void CheckTransferDoneAndRestore(struct Data_func_ov005_021e6e64_arg0 *arg0)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  arg0->field_2618 = arg0->field_28e7c->field_18;
  iVar2 = CheckTransferDoneAndFlag(arg0);
  bVar3 = iVar2 == 0;
  if (bVar3) {
    iVar2 = *(int *)(arg0->field_28e7c->padding_0 + 0x10);
    if (iVar2 == 3) {
      RestoreTransferState((struct Data_func_ov005_021e6ec4_arg0 *)arg0);
      { typedef struct { u32 x; u32 y; } Pair; *(Pair *)(&arg0->field_2588) = *(const Pair *)(target_02204fa0 + 0xfb8); }
      return;
    }
  }
  return;
}
