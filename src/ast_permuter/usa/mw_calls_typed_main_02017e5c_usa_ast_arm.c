/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelContainerFields main_02017e5c_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

struct Data_ResetChannelContainerFields_arg0 {
    u8 field_0;
    u8 padding_1[3];
    u32 field_4;
    u8 field_8;
    u8 padding_9[35];
    u32 field_2c;
    u32 field_30;
};

void ResetChannelContainerFields(struct Data_ResetChannelContainerFields_arg0 *arg0)
{
  arg0->field_30 = 0;
  arg0->field_2c = 0;
  arg0->field_0 = 0;
  arg0->field_4 = 0;
  arg0->field_8 = (arg0->field_8 & (~1)) | 1;
  arg0->field_8 = arg0->field_8 & (~4);
}

