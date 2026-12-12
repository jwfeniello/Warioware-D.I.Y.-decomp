/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleChannelReplyFlags main_0201ff60_usa_ghidra_dwarf_records_proto_relocated
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned short ushort;
typedef int bool;
struct Data_HandleChannelReplyFlags_arg0 {
    u8 padding_0[6982];
    u8 field_1b46;
    u8 field_1b47;
};
struct Data_HandleChannelReplyFlags_arg1 {
    u8 padding_0[2];
    u16 field_2;
};

void HandleChannelReplyFlags(struct Data_HandleChannelReplyFlags_arg0 *arg0,struct Data_HandleChannelReplyFlags_arg1 *arg1)

{
  ushort uVar1;
  
  uVar1 = arg1->field_2;
  arg0->field_1b46 = '\x01';
  arg0->field_1b47 = '\0';
  if (uVar1 != 0) {
    arg0->field_1b47 = '\x01';
  }
  return;
}

