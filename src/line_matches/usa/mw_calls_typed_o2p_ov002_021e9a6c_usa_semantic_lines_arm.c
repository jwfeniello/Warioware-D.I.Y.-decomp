/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMenuButtonFromLayout ov002_021e9a6c_usa_semantic_lines
#define SetEntryAnimation target_02011960_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef int bool;
struct Data_SetEntryAnimation_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov002_021e9a6c_arg1 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[12];
    u16 field_14;
    u16 field_16;
    u8 padding_18[2];
    u16 field_1a;
    u16 field_1c;
};
extern void SetEntryAnimation(struct Data_SetEntryAnimation_arg0 *, s32, s32);

void InitMenuButtonFromLayout(void *arg0, struct Data_func_ov002_021e9a6c_arg1 *arg1, uint slot_2)

{
  byte bVar1;
  ushort uVar2;

  
  arg1->field_4 = slot_2;
  SetEntryAnimation((struct Data_SetEntryAnimation_arg0 *)arg1,0,0);
  uVar2 = *(s16 *)(slot_2 + 4);
  arg1->field_14 = *(s16 *)(slot_2 + 2);
  arg1->field_16 = uVar2;
  bVar1 = *(byte *)(slot_2 + 7);
  arg1->field_1a = (ushort)*(byte *)(slot_2 + 6);
  arg1->field_1c = (ushort)bVar1;
  return;
}

