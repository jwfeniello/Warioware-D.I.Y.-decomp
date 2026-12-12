/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStreamBaseVirtual main_02028464_usa_semantic_lines
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef int bool;
struct Data_ConstructStreamBaseVirtual_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
};
struct Data_ConstructStreamBaseVirtual_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};

void ConstructStreamBaseVirtual(struct Data_ConstructStreamBaseVirtual_arg0 *arg0,struct Data_ConstructStreamBaseVirtual_arg1 *arg1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = arg1->field_4;
  arg0->field_0 = uVar1;
  *(uint *)((int)&arg0->field_0 + *(int *)(uVar1 - 0xc)) = arg1->field_8;
  arg0->field_4 = 0;
  arg0->field_8 = 0;
  arg0->field_c = 0;
  uVar1 = arg1->field_0;
  arg0->field_0 = uVar1;
  *(uint *)((int)&arg0->field_0 + *(int *)(uVar1 - 0xc)) = arg1->field_c;
  arg0->field_10 = 0;
  arg0->field_14 = 0;
  iVar2 = 0;
  do {
    (&arg0[1].field_0)[iVar2] = 0;
    iVar3 = iVar2 + 1;
    iVar2 = iVar3;
  } while (iVar3 < 8);
  return;
}

