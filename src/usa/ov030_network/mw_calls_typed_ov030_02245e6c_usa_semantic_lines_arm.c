/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef int bool;
typedef unsigned int undefined4;
typedef int code();
struct Data_func_ov030_02246acc_arg0_field20 {
    u8 padding_0[2048];
    u32 field_800;
};
struct Data_func_ov030_02246acc_arg0 {
    u8 padding_0[32];
    struct Data_func_ov030_02246acc_arg0_field20 * field_20;
    u32 field_24;
    u8 padding_28[12];
    u32 field_34;
    u32 field_38;
};
extern M2C_UNK * target_02245e14_a1(s32);
extern s32 target_02246acc_a1(struct Data_func_ov030_02246acc_arg0 *);
extern u8 target_02255858[];
extern u8 target_0225586c[];

int ov030_02245e6c_usa_semantic_lines(int slot_0)

{

  int *piVar1;
  struct Data_func_ov030_02246acc_arg0 *arg0;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar2 = 0;
  piVar1 = target_02245e14_a1(slot_0);
  if (piVar1 != (int *)0x0) {
    if (!((*(s32 * *)target_0225586c) == (int *)*(*(s32 * *)target_0225586c))) {
      *(int *)(*piVar1 + 4) = piVar1[1];
      *(int *)piVar1[1] = *piVar1;
      if ((*(s32 * *)target_0225586c) == piVar1) {
        (*(s32 * *)target_0225586c) = (int *)piVar1[1];
      }
    }
    else {
      (*(s32 * *)target_0225586c) = (int *)0x0;
    }
    arg0 = (struct Data_func_ov030_02246acc_arg0 *)piVar1[3];
    pcVar3 = *(code **)arg0[1].padding_0;
    uVar4 = *(undefined4 *)(arg0->padding_28 + 8);
    uVar5 = *(undefined4 *)(arg0->padding_28 + 4);
    target_02246acc_a1(arg0);
    (*(*(s32 (**)())target_02255858))(piVar1);
    (*pcVar3)(8,uVar4,uVar5);
    iVar2 = 1;
  }
  return iVar2;
}

