/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundRecordData main_02031da4_usa_layout_values
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned char uchar;
typedef int bool;
struct Data_CopySoundRecordData_arg0 {
    u8 padding_0[271];
    u8 field_10f;
    u8 field_110;
    u8 field_111;
    u8 field_112;
    u8 field_113;
};
struct Data_CopySoundRecordData_arg1 {
    u8 padding_0[271];
    u8 field_10f;
    u8 field_110;
    u8 field_111;
    u8 field_112;
    u8 field_113;
};

void CopySoundRecordData(struct Data_CopySoundRecordData_arg0 *arg0,struct Data_CopySoundRecordData_arg1 *arg1)

{
  int iVar1;
  struct Data_CopySoundRecordData_arg0 *pDVar2;
  uchar *puVar3;
  struct Data_CopySoundRecordData_arg1 *pDVar4;
  uchar *puVar5;
  
  iVar1 = 0x80;
  pDVar4 = arg1;
  pDVar2 = arg0;
  do {
    iVar1 = iVar1 + -1;
    pDVar2->padding_0[0] = pDVar4->padding_0[0];
    pDVar2 = (struct Data_CopySoundRecordData_arg0 *)(pDVar2->padding_0 + 1);
    pDVar4 = (struct Data_CopySoundRecordData_arg1 *)(pDVar4->padding_0 + 1);
  } while (iVar1 != 0);
  iVar1 = 0x80;
  puVar5 = arg1->padding_0 + 0x80;
  puVar3 = arg0->padding_0 + 0x80;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  iVar1 = 5;
  puVar5 = arg1->padding_0 + 0x100;
  puVar3 = arg0->padding_0 + 0x100;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  iVar1 = 5;
  puVar5 = arg1->padding_0 + 0x105;
  puVar3 = arg0->padding_0 + 0x105;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  iVar1 = 5;
  puVar5 = arg1->padding_0 + 0x10a;
  puVar3 = arg0->padding_0 + 0x10a;
  do {
    iVar1 = iVar1 + -1;
    *puVar3 = *puVar5;
    puVar3 = puVar3 + 1;
    puVar5 = puVar5 + 1;
  } while (iVar1 != 0);
  arg0->field_10f = arg1->field_10f;
  arg0->field_110 = arg1->field_110;
  arg0->field_111 = arg1->field_111;
  arg0->field_112 = arg1->field_112;
  arg0->field_113 = arg1->field_113;
  return;
}
